#include "overcurrent_timer.h"

void overcurrent_timer_init(OvercurrentTimer *timer, uint32_t duration_ms)
{
    *timer = (OvercurrentTimer){ .duration_ms = duration_ms };
}

bool overcurrent_timer_step(OvercurrentTimer *timer, uint32_t now_ms,
                            bool sample_valid, bool over_limit)
{
    if (!sample_valid || !over_limit) {
        timer->tracking = false;
        timer->met = false;
        return false;
    }

    if (!timer->tracking) {
        timer->started_at_ms = now_ms;
        timer->tracking = true;
    }

    /* Convert the difference back to uint32_t to preserve wraparound. */
    const uint32_t elapsed_ms = (uint32_t)(now_ms - timer->started_at_ms);
    if (elapsed_ms >= timer->duration_ms) {
        timer->met = true;
    }
    return timer->met;
}
