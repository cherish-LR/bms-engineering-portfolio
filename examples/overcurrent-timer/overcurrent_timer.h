#ifndef OVERCURRENT_TIMER_H
#define OVERCURRENT_TIMER_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t duration_ms;
    uint32_t started_at_ms;
    bool tracking;
    bool met;
} OvercurrentTimer;

/* The caller owns each timer. Initialize before calling overcurrent_timer_step. */
void overcurrent_timer_init(OvercurrentTimer *timer, uint32_t duration_ms);

/*
 * Provide timestamps in chronological order, modulo 2^32 ms. Before the
 * duration is met, the span since the first over-limit sample must be less
 * than one full timestamp cycle. The result describes the sampled inputs only.
 */
bool overcurrent_timer_step(OvercurrentTimer *timer, uint32_t now_ms,
                            bool sample_valid, bool over_limit);

#endif
