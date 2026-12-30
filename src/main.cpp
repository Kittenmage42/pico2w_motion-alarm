#include <stdio.h>
#include <algorithm>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

constexpr uint PIR_PIN = 15;



void alarm(uint gpio, uint repeats,
           uint duration_ms, uint off_duration_ms, uint freq) {
    if (freq == 0) return;

    gpio_set_function(gpio, GPIO_FUNC_PWM);

    uint slice = pwm_gpio_to_slice_num(gpio);
    uint channel = pwm_gpio_to_channel(gpio);

    // PWM-Zähler möglichst nahe an 1 MHz einstellen.
    uint32_t clock_hz = clock_get_hz(clk_sys);
    float divider = static_cast<float>(clock_hz) / 1000000.0f;

    pwm_set_clkdiv(slice, divider);
    pwm_set_wrap(slice, 1000000 / freq - 1);
    pwm_set_chan_level(slice, channel, (1000000 / freq) / 2);

    for (uint i = 0; i < repeats; ++i) {
        pwm_set_enabled(slice, true);
        sleep_ms(duration_ms);

        pwm_set_enabled(slice, false);
        sleep_ms(off_duration_ms);
    }
}

int main() {
    stdio_init_all();
    
    sleep_ms(100); // Wait for USB to be ready

    if (cyw43_arch_init()) {
        printf("Wi-Fi init failed\n");
        return -1;
    }
    
    const uint LED_PIN = CYW43_WL_GPIO_LED_PIN;

    gpio_init(PIR_PIN);
    gpio_set_dir(PIR_PIN, GPIO_IN);
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    
    while (true) {
        
        if (gpio_get(PIR_PIN)) {
            printf("Motion detected!\n");
            cyw43_arch_gpio_put(LED_PIN, 1); // Turn on LED
            alarm(14, 4, 400, 200, 800); // Activate alarm
            cyw43_arch_gpio_put(LED_PIN, 0); // Turn off LED
            while (gpio_get(PIR_PIN)) {
                sleep_ms(100); // Wait until motion stops
            }
        }
    }
}
