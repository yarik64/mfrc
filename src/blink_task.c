// blink_task.c

#include "blink_task.h"

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "hardware/pwm.h"
#include "hardware/spi.h"


#include "mfrc522.h"
// #include "md5.h"

// PINS: 2 && 6


#ifndef RELAY_PIN
#define RELAY_PIN 29
#endif
// Delay between led blinking
#define LED_DELAY_MS 2000

void blink_task_emb(__unused void *params) {
    bool on = false;
    printf("blink_task_emb starts\n");
    // pico_init_led();
    while (true) {
        static int last_core_id = -1;
        if (portGET_CORE_ID() != last_core_id) {
            last_core_id = portGET_CORE_ID();
            printf("blink task is on core %d\n", last_core_id);
        }
        gpio_put(PICO_DEFAULT_LED_PIN, on= !on);
        sleep_ms(LED_DELAY_MS);
    }
}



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

void rfid_task(__unused void *params) {

    uint8_t tag1[] = {0x1b, 0x43, 0x90, 0x6f};
    uint8_t tag2[] = {0x73, 0xa6, 0x8a, 0x35};


	MFRC522Ptr_t mfrc = MFRC522_Init();
    PCD_Init(mfrc, spi0);
    // Initialise UART 0
    // uart_init(uart0, 115200);

	printf("Hello rfid!!!\n\n");
    int count = 0;
    while(1) {
        static int last_core_id = -1;
        if (portGET_CORE_ID() != last_core_id) {
            last_core_id = portGET_CORE_ID();
            printf("main task is on core %d\n", last_core_id);
        }
        printf("Hello from main task count=%u\n", count++);
        vTaskDelay(3000);
        //Wait for new card
        printf("Waiting for card\n\r");
        while(!PICC_IsNewCardPresent(mfrc));
        //Select the card
        printf("Selecting card\n\r");
        PICC_ReadCardSerial(mfrc);

        //Show UID on serial monitor
        // printf("PICC dump: \n\r");
        // PICC_DumpToSerial(mfrc, &(mfrc->uid));

        //Authorization with uid
        printf("Uid is: ");
        for(int i = 0; i < 4; i++) {
            printf("%x ", mfrc->uid.uidByte[i]);
        } printf("\n\r");

		// uint8_t result[16];
		// md5String(mfrc->uid, result);

        if(memcmp(mfrc->uid.uidByte, tag1, 4) == 0  ||
           memcmp(mfrc->uid.uidByte, tag2, 4) == 0) {
            printf("Authentication Success\n\r");
			gpio_put(RELAY_PIN, 0);
			gpio_put(PICO_DEFAULT_LED_PIN, 1);

			sleep_ms(3000);

			gpio_put(RELAY_PIN, 1);
			gpio_put(PICO_DEFAULT_LED_PIN, 0);
        } else {
            printf("Authentication Failed\n\r");
			blink_sig(500);
			sleep_ms(2000);
        }
    }
}
