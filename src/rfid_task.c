// rfid_task.c

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "hardware/pwm.h"
#include "hardware/spi.h"


#include "rfid_task.h"
// #include "rfid_queue.h"
#include "proc_communication.h"

#include "mfrc522.h"
// #include "md5.h"

// PINS: 2 && 6


#ifndef RELAY_PIN
#define RELAY_PIN 29
#endif
// Delay between led blinking
#define LED_DELAY_MS 2000


void print_uid(uint8_t* uid) {
	printf("print uid: UID:= ");
	for (int i=0; i<4;  i++)  printf("%x ", uid[i]);
	printf("\n");
}

void rfid_task(__unused void *params) {
	// This task listen rfid module and send data to rfid quene
	MFRC522Ptr_t mfrc = MFRC522_Init();
    PCD_Init(mfrc, spi0);

	printf("Hello rfid!!!\n\n");
    int count = 0;
	uint8_t uid[4] = {0, 0, 0, 0};
	bool auth_success = false;

	for(;;) {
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
		for(int i = 0; i < 4; i++) { printf("%x ", mfrc->uid.uidByte[i]); }


		memcpy(&uid, mfrc->uid.uidByte, (uint8_t)sizeof(uid));
        printf("Uid is: ");
		for(int i = 0; i < 4; i++) { printf("%x ", uid[i]); }
		print_uid(uid);
		// uint8_t result[16];
		// md5String(mfrc->uid, result);

		// тут посылается UID задаче auth.
		// Если все хорошо- выполняется задача "открыть",
		// если нет - "сигнализировать неправильную карточку"
		if (
				xQueueSend(
						xRfidQueue,
						&uid,
						pdMS_TO_TICKS(100)
				) == pdPASS) {
            // printf("UID send:");
			// print_uid(uid);
			sleep_ms(2000);
        }
		// если карточка - мастер, то включается админский режим
		// он пока имеет одну опцию - добавить карточку, если ее нет в разрешенном списке, если есть - убрать оттуда

    }
}

