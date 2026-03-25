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
    // pico_init_led();
    gpio_init(   2);
    gpio_set_dir(2, GPIO_OUT);
    while (true) {
        static int last_core_id = -1;
        if (portGET_CORE_ID() != last_core_id) {
            last_core_id = portGET_CORE_ID();
            printf("blink task is on core %d\n", last_core_id);
        }
        gpio_put(2, on= !on);
        sleep_ms(1300);
    }
}


void blink_task_red(__unused void *params) {
    bool on = false;
    printf("blink_task_red starts\n");
    // pico_init_led();
    gpio_init(   6);
    gpio_set_dir(6,
				 GPIO_OUT);
    while (true) {
        static int last_core_id = -1;
        if (portGET_CORE_ID() != last_core_id) {
            last_core_id = portGET_CORE_ID();
            printf("blink task is on core %d\n", last_core_id);
        }
        gpio_put(6, on= !on);
        sleep_ms(300);
    }
}

void blink_task_green(__unused void *params) {
    bool on = false;
    printf("blink_task_green starts\n");
    // pico_init_led();
    gpio_init(   5);
    gpio_set_dir(5, GPIO_OUT);
    while (true) {
        gpio_put(5, on= !on);
        sleep_ms(2000);
    }
}

