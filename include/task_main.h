
// task_main.h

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

#include "task_blink.h"
#include "task_rfid.h"
#include "task_auth.h"
#include "task_door.h"
#include "task_macro_user.h"


/////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////


void task_main(__unused void *params);


#endif

