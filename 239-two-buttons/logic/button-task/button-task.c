#include "button-task/button-task.h"
#include "platform/platform.h"
#include "systime/systime.h"

#define MAX_BUTTONS 2
#define LONG_PRESS_US 1000000

typedef enum { BTN_RELEASED, BTN_PRESSING, BTN_PRESSED, BTN_RELEASING } btn_state_t;

static btn_state_t states[MAX_BUTTONS];
static uint64_t timers[MAX_BUTTONS];
static uint32_t counts[MAX_BUTTONS];
static button_task_callback_t short_callbacks[MAX_BUTTONS];
static button_task_callback_t long_callbacks[MAX_BUTTONS];
static bool long_reported[MAX_BUTTONS];

void button_task_init(uint32_t id, button_task_callback_t on_press) {
    states[id] = BTN_RELEASED;
    counts[id] = 0;
    short_callbacks[id] = on_press;
    long_callbacks[id] = NULL;
    long_reported[id] = false;
}

void button_task_init_long(uint32_t id, button_task_callback_t on_long_press) {
    long_callbacks[id] = on_long_press;
}

void button_task_handle(void) {
    for (uint32_t i = 0; i < MAX_BUTTONS; i++) {
        bool pressed = platform_button_read(i == 0 ? PLATFORM_BUTTON_LED : PLATFORM_BUTTON_PERIOD);
        uint64_t now = systime_us();
        switch (states[i]) {
            case BTN_RELEASED:
                if (pressed) { states[i] = BTN_PRESSING; timers[i] = now; long_reported[i] = false; }
                break;
            case BTN_PRESSING:
                if (!pressed) { states[i] = BTN_RELEASED; }
                else if (now - timers[i] > 20000) {
                    states[i] = BTN_PRESSED;
                    counts[i]++;
                    if (!long_callbacks[i] && short_callbacks[i]) short_callbacks[i]();
                }
                break;
            case BTN_PRESSED:
                if (!pressed) { states[i] = BTN_RELEASING; timers[i] = now; }
                else if (long_callbacks[i] && !long_reported[i] && (now - timers[i]) > LONG_PRESS_US) {
                    long_reported[i] = true;
                    long_callbacks[i]();
                }
                break;
            case BTN_RELEASING:
                if (pressed) states[i] = BTN_PRESSED;
                else if (now - timers[i] > 20000) {
                    states[i] = BTN_RELEASED;
                    if (long_callbacks[i] && !long_reported[i] && short_callbacks[i]) short_callbacks[i]();
                }
                break;
        }
    }
}

bool button_task_is_pressed(uint32_t id) {
    return states[id] == BTN_PRESSED || states[id] == BTN_RELEASING;
}

uint32_t button_task_get_press_count(uint32_t id) { return counts[id]; }