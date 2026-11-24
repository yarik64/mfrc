// task_blink.c

#include "task_blink.h"

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "hardware/pwm.h"

// PINS: 2 && 6

// Delay between led blinking
#define LED_DELAY_MS 2000



void task_blink_white(__unused void *params) {
    bool on = false;
    printf("blink_white starts\n");
    gpio_init(2);
    gpio_set_dir(2, GPIO_OUT);
    for(;;) {
        gpio_put(2, on= !on);
        sleep_ms(1300);
    }
}


void task_blink_red(__unused void *params) {
    bool on = false;
    printf("blink_red starts\n");
    gpio_init(6);
    gpio_set_dir(6, GPIO_OUT);
    for(;;) {
        gpio_put(6, on= !on);
        sleep_ms(300);
    }
}

void task_blink_green(__unused void *params) {
    bool on = false;
    printf("blink_green starts\n");
    gpio_init(5);
    gpio_set_dir(5, GPIO_OUT);
    for(;;) {
        gpio_put(5, on= !on);
        sleep_ms(2000);
    }
}

void task_blink_sig(__unused void *params) {
	gpio_put(PICO_DEFAULT_LED_PIN, 1);
	sleep_ms(300);
	gpio_put(PICO_DEFAULT_LED_PIN, 0);
	sleep_ms(300);
	gpio_put(PICO_DEFAULT_LED_PIN, 1);
	sleep_ms(300);
	gpio_put(PICO_DEFAULT_LED_PIN, 0);
	sleep_ms(300);
	gpio_put(PICO_DEFAULT_LED_PIN, 1);
	sleep_ms(300);
	gpio_put(PICO_DEFAULT_LED_PIN, 0);
	sleep_ms(300);
}
