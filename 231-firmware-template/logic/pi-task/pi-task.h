#pragma once
#include <stdbool.h>
#include <stdint.h>

#define PI_TERMS_PER_CALL 100

typedef enum { PI_NOT_STARTED, PI_RUNNING, PI_READY } pi_state_t;

bool pi_task_start(uint32_t terms);
void pi_task_handle(void);
bool pi_task_get_result(double *value, uint32_t *ms);