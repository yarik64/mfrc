// rfid_task.h

#ifndef RFID_TASK_H
#define RFID_TASK_H

////////////////////////////////
///////  INCLUDE HEADERS  //////
////////////////////////////////

#include "FreeRTOS.h"
#include "task.h"

////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////




void rfid_task(__unused void *params);
void print_uid(uint8_t* uid);


#endif

