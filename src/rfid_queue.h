#ifndef RFID_QUEUE_H
#define RFID_QUEUE_H

#include "FreeRTOS.h"
#include "queue.h"


extern QueueHandle_t xRfidQueue;

void vQueueInit(void);

#endif
