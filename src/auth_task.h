// auth_task.h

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

#include "main_task.h"

////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////



void auth_task(__unused void *params);


#endif

