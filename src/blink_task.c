// blink_task.c

#include "blink_task.h"

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "hardware/pwm.h"

// PINS: 2 && 6

// Delay between led blinking
#define LED_DELAY_MS 2000



void blink_task_white(__unused void *params) {
    bool on = false;
    printf("blink_task_white starts\n");
    gpio_init(2);
    gpio_set_dir(2, GPIO_OUT);
    for(;;) {
        gpio_put(2, on= !on);
        sleep_ms(1300);
    }
}


void blink_task_red(__unused void *params) {
    bool on = false;
    printf("blink_task_red starts\n");
    gpio_init(6);
    gpio_set_dir(6, GPIO_OUT);
    for(;;) {
        gpio_put(6, on= !on);
        sleep_ms(300);
    }
}

void blink_task_green(__unused void *params) {
    bool on = false;
    printf("blink_task_green starts\n");
    gpio_init(5);
    gpio_set_dir(5, GPIO_OUT);
    for(;;) {
        gpio_put(5, on= !on);
        sleep_ms(2000);
    }
}

void blink_task_sig(__unused void *params) {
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
