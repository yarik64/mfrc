// rfid_queue.c

#include "rfid_queue.h"

QueueHandle_t xRfidQueue = NULL;

void vQueueInit(void){
	xRfidQueue = xQueueCreate(3, sizeof(uint8_t) * 4);
}

