/**
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

// Output PWM signals on pins 0 and 1

//////////////////////////////// ///////  include headers  //////
////////////////////////////////

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"


// freertos headers
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "timers.h"
#include "semphr.h"
// #include "croutine.h"


// project headers
#include "task_macro_user.h"
#include "main_task.h"
#include "proc_communication.h"


////////////////////////////////
///  end of include headers  ///
////////////////////////////////

// Perform initialisation
int pico_led_init(void) {
    gpio_init(   PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    gpio_init(   RELAY_PIN);
    gpio_set_dir(RELAY_PIN, GPIO_OUT);
    return 0;
}

int blink_sig(int time) {
    int p = PICO_DEFAULT_LED_PIN;
	for(int i=0; i<1; i++) {
	    gpio_put(p, 1);
	    sleep_ms(time);
	    gpio_put(p, 0);
	    sleep_ms(time);
	    gpio_put(p, 1);
	    sleep_ms(time);
	    gpio_put(p, 0);
	}
}


int main() {
    stdio_init_all();
    uart_init(uart0, 115200);
	pico_led_init();
	gpio_put(RELAY_PIN, 1);
	gpio_put(PICO_DEFAULT_LED_PIN, 0);

	blink_sig(500);
//////////////////////////////////////
///             FREE RTOS         ///
/////////////////////////////////////
    const char *rtos_name;
    rtos_name = "FreeRTOS";

    printf("Starting %s on both cores:\n", rtos_name);

/////////////////////////////////////////////////
/// queue ///
/////////////////////////////////////////////////

	vQueueInit();

/////////////////////////////////////////////////
/// timers ///
/////////////////////////////////////////////////

	vTimersInit();

/////////////////////////////////////////////////
/// semaphores ///
/////////////////////////////////////////////////

	vSemaphoreInit();


    TaskHandle_t task;
    xTaskCreate(
				main_task,
				"MainThread",
				MAIN_TASK_STACK_SIZE,
				NULL,
				MAIN_TASK_PRIORITY,
				&task);

    vTaskStartScheduler();

//////////////////////////////////////
///        END OF FREE RTOS        ///
//////////////////////////////////////
}



