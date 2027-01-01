#include <stdio.h>
#include <algorithm>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

constexpr uint PIR_PIN = 15;
constexpr uint BUZZER_PIN = 14;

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
    gpio_init(BUZZER_PIN);
    gpio_set_dir(BUZZER_PIN, GPIO_OUT);
    
    while (true) {
        
        if (gpio_get(PIR_PIN)) {
            printf("Motion detected!\n");
            cyw43_arch_gpio_put(LED_PIN, 1); // Turn on LED
            gpio_put(BUZZER_PIN, 1); // Turn on buzzer
            cyw43_arch_gpio_put(LED_PIN, 0); // Turn off LED
            gpio_put(BUZZER_PIN, 0); // Turn off buzzer
        }
    }
}
