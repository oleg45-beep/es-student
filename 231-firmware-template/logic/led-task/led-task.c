#include "led-task/led-task.h"
#include "platform/platform.h"
#include "systime/systime.h"
#include <stdbool.h>

static led_state_t state;
static uint32_t period_ms = 1000;
static uint64_t last_toggle_us = 0;
static bool led_on = false;

void led_task_init(void) {
    led_task_set_state(LED_STATE_BLINK);
}

void led_task_set_state(led_state_t new_state) {
    state = new_state;
    switch (state) {
        case LED_STATE_OFF: platform_led_set(false); led_on = false; break;
        case LED_STATE_ON: platform_led_set(true); led_on = true; break;
        case LED_STATE_BLINK: last_toggle_us = 0; led_on = true; platform_led_set(true); break;
    }
}

void led_task_handle(void) {
    switch (state) {
        case LED_STATE_BLINK:
            if (systime_period_elapsed(&last_toggle_us, (uint64_t)period_ms * 1000 / 2)) {
                led_on = !led_on;
                platform_led_set(led_on);
            }
            break;
        default: break;
    }
}

void led_task_next_state(void) {
    if (state == LED_STATE_OFF) led_task_set_state(LED_STATE_ON);
    else if (state == LED_STATE_ON) led_task_set_state(LED_STATE_BLINK);
    else led_task_set_state(LED_STATE_OFF);
}

void led_task_next_period(void) {
    if (period_ms == 250) period_ms = 500;
    else if (period_ms == 500) period_ms = 1000;
    else period_ms = 250;
}

void led_task_blink(void) {
    led_task_set_state(LED_STATE_BLINK);
}

bool led_task_set_period_ms(uint32_t p) {
    if (p == 0) return false;
    period_ms = p;
    return true;
}

uint32_t led_task_get_period_ms(void) { return period_ms; }
led_state_t led_task_get_state(void) { return state; }