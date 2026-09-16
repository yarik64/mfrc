// door_task.h

#ifndef DOOR_TASK_H
#define DOOR_TASK_H

////////////////////////////////
///////  INCLUDE HEADERS  //////
////////////////////////////////

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "main_task.h"

////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////



void vDoorTimerCallback( TimerHandle_t xTimer );
void door_task(__unused void *params);


#endif

