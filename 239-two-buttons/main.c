#include "firmware.h"
#include "platform/platform.h"
#include "logic/api/api.h"
#include "logic/led-task/led-task.h"
#include "logic/button-task/button-task.h"
#include "logic/pi-task/pi-task.h"
#include "systime/systime.h"
#include "profiling/profiling.h"
#include "logging/log.h"

enum { SW_LOOP, SW_CMD, SW_LED, SW_BUTTON, SW_PI };

int main(void) {
    platform_init();
    LOG_INF("%s %s\n", FIRMWARE_NAME, FIRMWARE_VERSION);
    
    profiling_stopwatch_init(SW_LOOP, "loop");
    profiling_stopwatch_init(SW_CMD, "command");
    profiling_stopwatch_init(SW_LED, "led");
    profiling_stopwatch_init(SW_BUTTON, "button");
    profiling_stopwatch_init(SW_PI, "pi");
    
    led_task_init();
    button_task_init(PLATFORM_BUTTON_LED, led_task_next_state);
    button_task_init_long(PLATFORM_BUTTON_LED, led_task_blink); 
    button_task_init(PLATFORM_BUTTON_PERIOD, led_task_next_period);
    
    while (1) {
        profiling_start(SW_LOOP);
        profiling_start(SW_CMD);
        const command_t *cmd = stdio_text_protocol_handle();
        if (cmd) api_handle(cmd);
        profiling_stop(SW_CMD);
        
        profiling_start(SW_LED); led_task_handle(); profiling_stop(SW_LED);
        profiling_start(SW_BUTTON); button_task_handle(); profiling_stop(SW_BUTTON);
        profiling_start(SW_PI); pi_task_handle(); profiling_stop(SW_PI);
        
        profiling_stop(SW_LOOP);
    }
}