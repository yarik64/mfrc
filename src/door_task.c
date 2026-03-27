// door_task.c

#include "door_task.h"
#include "proc_communication.h"

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "timers.h"


#include "hardware/pwm.h"
#include "hardware/spi.h"


void vDoorTimerCallback( TimerHandle_t xTimer )
{
    // Получаем ID таймера (если нужно различать таймеры)
    uint32_t ulTimerID = ( uint32_t ) pvTimerGetTimerID( xTimer );
    
    // Переключаем светодиод (неблокирующая операция)
	gpio_put(RELAY_PIN, 1);
	gpio_put(PICO_DEFAULT_LED_PIN, 0);
	printf("Door is closed now!!!\n");
    // Можно отправить сообщение в очередь для задачи обработки
    // xQueueSend(xQueue, &data, 0); 
}

void door_task(__unused void *params) {
    for(;;) {
		///  my code here  ///
		if (xSemaphoreTake(xAuthSemaphore, portMAX_DELAY) == pdTRUE) {
			// open the door
				printf("Door is open!!!\n");
				gpio_put(RELAY_PIN, 0);
				gpio_put(PICO_DEFAULT_LED_PIN, 1);

				sleep_ms(3000);

			}
			if( xTimerStart( xDoorTimer, 0 ) != pdPASS ) { printf("Door timer error!!!"); }
		/// end of my code ///
    }
}

