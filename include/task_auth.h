// task_auth.h

#ifndef AUTH_TASK_H
#define AUTH_TASK_H

////////////////////////////////
///////  INCLUDE HEADERS  //////
////////////////////////////////

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "task_main.h"

////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////



void task_auth(__unused void *params);


#endif

