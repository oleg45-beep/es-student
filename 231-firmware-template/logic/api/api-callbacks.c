#include "api/api-commands.h"
#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
#include "device/device.h"
#include "systime/systime.h"
#include "profiling/profiling.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>

static bool parse_u32(const char *text, uint32_t *value) {
    if (!isdigit((unsigned char)text[0])) return false;
    char *end; errno = 0;
    unsigned long num = strtoul(text, &end, 10);
    if (*end != '\0' || errno == ERANGE || num > UINT32_MAX) return false;
    *value = (uint32_t)num; return true;
}

static void cmd_led_enable(const command_t *cmd) { led_task_set_state(LED_STATE_ON); printf("led: on, period %u ms\n", led_task_get_period_ms()); }
static void cmd_led_disable(const command_t *cmd) { led_task_set_state(LED_STATE_OFF); printf("led: off, period %u ms\n", led_task_get_period_ms()); }
static void cmd_led_blink(const command_t *cmd) { led_task_set_state(LED_STATE_BLINK); printf("led: blink, period %u ms\n", led_task_get_period_ms()); }

static void cmd_led_period(const command_t *cmd) {
    uint32_t p;
    if (cmd->argc != 1 || !parse_u32(cmd->argv[0], &p)) { printf("error: usage led_period <period_ms>\n"); return; }
    if (!led_task_set_period_ms(p)) { printf("error: period_ms must be greater than 0\n"); return; }
    printf("led: %s, period %u ms\n", 
           led_task_get_state() == LED_STATE_ON ? "on" : 
           (led_task_get_state() == LED_STATE_OFF ? "off" : "blink"), p);
}

static void cmd_button(const command_t *cmd) {
    for (uint32_t i = 0; i < 2; i++) {
        printf("button %u: %s, presses %u\n", i+1, 
               button_task_is_pressed(i) ? "pressed" : "released", 
               button_task_get_press_count(i));
    }
}

static void cmd_uptime(const command_t *cmd) { printf("uptime: %llu ms\n", systime_ms()); }

static void cmd_info(const command_t *cmd) {
    device_info_t info; device_get_info(&info);
    printf("name: es-led-module\n");
    printf("version: 1.0.0\n");
    printf("project: 231-firmware-template\n");
    printf("repo: https://github.com/oleg45-beep/es-student\n");
    printf("board: %s\n", info.board);
    printf("serial: %s\n", info.serial);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n", info.manufacturer, info.part, info.revision);
    printf("pico-sdk: %s\n", info.sdk_version);
}

static void cmd_pi_start(const command_t *cmd) {
    uint32_t terms = 1000000;
    if (cmd->argc > 1) { printf("error: usage pi_start [<terms>]\n"); return; }
    if (cmd->argc == 1 && !parse_u32(cmd->argv[0], &terms)) { printf("error: usage pi_start [<terms>]\n"); return; }
    if (terms == 0) { printf("error: terms must be greater than 0\n"); return; }
    if (!pi_task_start(terms)) { printf("error: pi is busy\n"); return; }
    printf("pi: started, %u terms\n", terms);
}

static void cmd_pi(const command_t *cmd) {
    double val; uint32_t ms;
    if (pi_task_get_result(&val, &ms)) printf("pi: %.9f in %u ms\n", val, ms);
    else printf("pi: running\n");
}

static void cmd_profiling(const command_t *cmd) {
#if PROFILING_ENABLED
    for (uint32_t i = 0; i < 5; i++) {
        profiling_result_t r;
        if (profiling_get(i, &r)) printf("%-10s count %u mean %.2f us max %u us\n", r.name, r.count, r.count ? (float)r.sum_us / r.count : 0.0, r.max_us);
    }
#else
    printf("profiling is disabled in this build\n");
#endif
}

static void cmd_profiling_reset(const command_t *cmd) {
#if PROFILING_ENABLED
    profiling_reset();
#endif
    printf("profiling reset\n");
}

const api_command_t api_commands[] = {
    { "led_enable", "turn led on", cmd_led_enable },
    { "led_disable", "turn led off", cmd_led_disable },
    { "led_blink", "set led to blink", cmd_led_blink },
    { "led_period", "led_period <period_ms>", cmd_led_period },
    { "button", "button state and press count", cmd_button },
    { "uptime", "time since reset", cmd_uptime },
    { "info", "device passport", cmd_info },
    { "pi_start", "pi_start [terms]", cmd_pi_start },
    { "pi", "pi result", cmd_pi },
    { "profiling", "profiling results", cmd_profiling },
    { "profiling_reset", "reset profiling", cmd_profiling_reset },
};
const uint32_t api_command_count = sizeof(api_commands) / sizeof(api_commands[0]);