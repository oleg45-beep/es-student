#include "platform/platform.h"
#include "pico/stdlib.h"

#define LED_PIN 25
#define BUTTON_LED_PIN 15
#define BUTTON_PERIOD_PIN 14

typedef enum { PLATFORM_BUTTON_LED, PLATFORM_BUTTON_PERIOD } platform_button_t;

void platform_init(void) {
    stdio_init_all();
    gpio_init(LED_PIN); gpio_set_dir(LED_PIN, GPIO_OUT);
    
    gpio_init(BUTTON_LED_PIN); gpio_set_dir(BUTTON_LED_PIN, GPIO_IN); gpio_pull_up(BUTTON_LED_PIN);
    gpio_init(BUTTON_PERIOD_PIN); gpio_set_dir(BUTTON_PERIOD_PIN, GPIO_IN); gpio_pull_up(BUTTON_PERIOD_PIN);
}

void platform_led_set(bool on) { gpio_put(LED_PIN, on); }
// Вторая кнопка: вывод PLATFORM_BUTTON_PERIOD на пине 14
void platform_button_read_dummy(void) {}
bool platform_button_read_period(void) {
    return !gpio_get(BUTTON_PERIOD_PIN); // PLATFORM_BUTTON_PERIOD
}
bool platform_button_read(platform_button_t button) {
    if (button == PLATFORM_BUTTON_LED) return !gpio_get(BUTTON_LED_PIN);
    else return !gpio_get(BUTTON_PERIOD_PIN); // вывод второй кнопки
}