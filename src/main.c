/**
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

// Output PWM signals on pins 0 and 1

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/spi.h"
#include "mfrc522.h"
// #include "md5.h"

#define RELE_PIN 29


// Perform initialisation
int pico_led_init(void) {
    gpio_init(   PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    gpio_init(RELE_PIN);
    gpio_set_dir(RELE_PIN, GPIO_OUT);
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
	pico_led_init();
	gpio_put(RELE_PIN, 1);
	gpio_put(PICO_DEFAULT_LED_PIN, 0);


	blink_sig(500);

    uint8_t tag1[] = {0x1b, 0x43, 0x90, 0x6f};
    uint8_t tag2[] = {0x73, 0xa6, 0x8a, 0x35};


	MFRC522Ptr_t mfrc = MFRC522_Init();
    PCD_Init(mfrc, spi0);
    sleep_ms(1000);
    // Initialise UART 0
    uart_init(uart0, 115200);

	printf("Hello!!!\n\n");
    while(1) {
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
			gpio_put(RELE_PIN, 0);
			gpio_put(PICO_DEFAULT_LED_PIN, 1);

			sleep_ms(3000);

			gpio_put(RELE_PIN, 1);
			gpio_put(PICO_DEFAULT_LED_PIN, 0);
        } else {
            printf("Authentication Failed\n\r");
			blink_sig(500);
			sleep_ms(2000);
        }
    }
}



