/**
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

// Output PWM signals on pins 0 and 1

////////////////////////////////
/////  including headers  //////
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
#include "task_main.h"
#include "proc_communication.h"
#include "misc_fn.h"


////////////////////////////////
///  end of include headers  ///
////////////////////////////////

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
///                   QUEUE                   ///
/////////////////////////////////////////////////

	vQueueInit();

//////////////////////////////////////////////////
///                   TIMERS                   ///
//////////////////////////////////////////////////

	vTimersInit();

/////////////////////////////////////////////////
///               SEMAPHORES                  ///
/////////////////////////////////////////////////

	vSemaphoreInit();


    TaskHandle_t task;
    xTaskCreate(
				task_main,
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



