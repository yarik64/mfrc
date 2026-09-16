
// main_task.h

#ifndef MAIN_TASK_H
#define MAIN_TASK_H

////////////////////////////////
///////  INCLUDE HEADERS  //////
////////////////////////////////

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

#include "blink_task.h"
#include "rfid_task.h"
#include "auth_task.h"
#include "door_task.h"
#include "task_macro_user.h"


/////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////


void main_task(__unused void *params);


#endif

