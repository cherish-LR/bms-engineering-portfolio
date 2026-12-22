#include "overcurrent_timer.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *name;
    uint32_t timestamp_ms;
    bool valid;
    bool over_limit;
    bool expected;
} Sample;

static unsigned int checks;
static unsigned int failures;

static void check_sample(OvercurrentTimer *timer, const Sample *sample)
{
    const bool actual = overcurrent_timer_step(
        timer, sample->timestamp_ms, sample->valid, sample->over_limit);
    ++checks;
    if (actual != sample->expected) {
        ++failures;
        fprintf(stderr, "%s at %" PRIu32 " ms: expected %d, got %d\n",
                sample->name, sample->timestamp_ms, sample->expected, actual);
    }
}

static void check_sequence(OvercurrentTimer *timer, const Sample samples[],
                           size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        check_sample(timer, &samples[i]);
    }
}

#define COUNT_OF(array) (sizeof(array) / sizeof((array)[0]))

int main(void)
{
    OvercurrentTimer timer;
    const Sample boundary[] = {
        { "normal before the first over-limit sample", 42, true, false, false },
        { "first over-limit sample starts at zero", 100, true, true, false },
        { "duplicate timestamp adds no time", 100, true, true, false },
        { "irregular interval before the boundary", 194, true, true, false },
        { "999 ms does not meet the duration", 1099, true, true, false },
        { "1000 ms meets the duration", 1100, true, true, true },
        { "continued over-limit sample stays true", 1342, true, true, true },
        { "normal sample clears output", 1439, true, false, false },
        { "new event starts from zero", 1654, true, true, false },
        { "first eligible sample can arrive late", 2900, true, true, true },
    };
    overcurrent_timer_init(&timer, 1000);
    check_sequence(&timer, boundary, COUNT_OF(boundary));

    const Sample reset[] = {
        { "start pending event", 0, true, true, false },
        { "normal sample clears pending event", 800, true, false, false },
        { "next over-limit sample starts new event", 1000, true, true, false },
        { "invalid sample clears pending event", 1800, false, true, false },
        { "valid sample after invalidity starts anew", 2000, true, true, false },
        { "new event is still below threshold", 2999, true, true, false },
        { "new event reaches threshold", 3000, true, true, true },
        { "invalid sample clears true output", 3001, false, true, false },
        { "first sample after invalidity cannot keep true output", 3002, true, true, false },
    };
    overcurrent_timer_init(&timer, 1000);
    check_sequence(&timer, reset, COUNT_OF(reset));

    const Sample wrap[] = {
        { "start near wrap", UINT32_MAX - 400, true, true, false },
        { "399 ms before wrap", UINT32_MAX - 1, true, true, false },
        { "401 ms just after wrap", 0, true, true, false },
        { "999 ms after wrapped start", 598, true, true, false },
        { "1000 ms after wrapped start", 599, true, true, true },
    };
    overcurrent_timer_init(&timer, 1000);
    check_sequence(&timer, wrap, COUNT_OF(wrap));

    const Sample zero_duration[] = {
        { "invalid input does not meet zero duration", 0, false, true, false },
        { "normal input does not meet zero duration", 1, true, false, false },
        { "first valid over-limit sample meets zero duration", 2, true, true, true },
    };
    overcurrent_timer_init(&timer, 0);
    check_sequence(&timer, zero_duration, COUNT_OF(zero_duration));

    OvercurrentTimer left;
    OvercurrentTimer right;
    overcurrent_timer_init(&left, 1000);
    overcurrent_timer_init(&right, 2000);
    check_sample(&left, &(Sample){ "left starts", 100, true, true, false });
    check_sample(&right, &(Sample){ "right starts", 200, true, true, false });
    check_sample(&left, &(Sample){ "left reaches its own threshold", 1100, true, true, true });
    check_sample(&right, &(Sample){ "right remains below threshold", 1100, true, true, false });
    check_sample(&left, &(Sample){ "left clears independently", 1400, true, false, false });
    check_sample(&right, &(Sample){ "right reaches threshold with left cleared", 2200, true, true, true });

    printf("%u / %u checks passed\n", checks - failures, checks);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
