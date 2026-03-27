// auth_task.c

#include "auth_task.h"
#include "rfid_queue.h"

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "hardware/pwm.h"
#include "hardware/spi.h"




bool rfid_auth(uint8_t* uid) {
    uint8_t  tag1[] = {0x1b, 0x43, 0x90, 0x6f};
    uint8_t  tag2[] = {0x73, 0xa6, 0x8a, 0x35};
	uint8_t* tags[] = {tag1, tag2};

	for(int i = 0; i < sizeof(tags) / sizeof(tags[0]); i++ ) {
		if(memcmp(uid, tags[i], sizeof(tags[0])) == 0) {
			if(i == 0) { 
				// management task
			} else
				return true;
		}
	}
	return false;
}

void auth_task(__unused void *params) {
    uint8_t uid[4] = {0, 0, 0, 0};
    printf("auth task starts\n");
    for(;;) {
		///  my code here  ///
		if (xQueueReceive(xRfidQueue, &uid, portMAX_DELAY) == pdPASS) {
            // Данные получены, можно обрабатывать
            printf("Получено: ", uid);
			for(int i = 0; i < 4; i++) { printf("%x ", uid[i]); }

			print_uid(uid);

			if(rfid_auth(uid)) {
				printf("Authentication Success\n\r");
				gpio_put(RELAY_PIN, 0);
				gpio_put(PICO_DEFAULT_LED_PIN, 1);

				sleep_ms(3000);

				gpio_put(RELAY_PIN, 1);
				gpio_put(PICO_DEFAULT_LED_PIN, 0);
			} else {
				printf("Authentication Failed\n");
				blink_sig(500);
			}
        }
		/// end of my code ///
    }
}

