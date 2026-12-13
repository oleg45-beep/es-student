#include "profiling/profiling.h"
#include "systime/systime.h"
#include <string.h>

#if PROFILING_ENABLED
#define MAX_STOPWATCHES 10
static profiling_result_t results[MAX_STOPWATCHES];
static uint64_t starts[MAX_STOPWATCHES];
static uint32_t watch_count = 0;

void profiling_stopwatch_init(uint32_t id, const char *name) {
    if (id < MAX_STOPWATCHES) {
        results[id].name = name;
        results[id].count = 0;
        results[id].sum_us = 0;
        results[id].max_us = 0;
        if (id >= watch_count) watch_count = id + 1;
    }
}

void profiling_start(uint32_t id) {
    if (id < MAX_STOPWATCHES) starts[id] = systime_us();
}

void profiling_stop(uint32_t id) {
    if (id < MAX_STOPWATCHES) {
        uint64_t elapsed = systime_us() - starts[id];
        results[id].count++;
        results[id].sum_us += (uint32_t)elapsed;
        if (elapsed > results[id].max_us) results[id].max_us = (uint32_t)elapsed;
    }
}

bool profiling_get(uint32_t id, profiling_result_t *result) {
    if (id < watch_count) {
        *result = results[id];
        return true;
    }
    return false;
}

void profiling_reset(void) {
    for (uint32_t i = 0; i < watch_count; i++) {
        results[i].count = 0;
        results[i].sum_us = 0;
        results[i].max_us = 0;
    }
}
#endif