#include "pi-task/pi-task.h"
#include "systime/systime.h"

static pi_state_t state = PI_NOT_STARTED;
static uint32_t target_terms, current_term;
static double sum, sign;
static double result;
static uint64_t start_us, end_us;

bool pi_task_start(uint32_t terms) {
    if (state == PI_RUNNING) return false;
    target_terms = terms;
    current_term = 0;
    sum = 0.0; sign = 1.0;
    state = PI_RUNNING;
    start_us = systime_us();
    return true;
}

void pi_task_handle(void) {
    if (state != PI_RUNNING) return;
    uint32_t end = current_term + PI_TERMS_PER_CALL;
    if (end < current_term || end > target_terms) end = target_terms;
    for (; current_term < end; current_term++) {
        sum += sign / (2.0 * current_term + 1.0);
        sign = -sign;
    }
    if (current_term >= target_terms) {
        result = 4.0 * sum;
        end_us = systime_us();
        state = PI_READY;
    }
}

bool pi_task_get_result(double *value, uint32_t *ms) {
    if (state != PI_READY) return false;
    *value = result;
    *ms = (uint32_t)((end_us - start_us) / 1000);
    return true;
}