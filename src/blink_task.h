// blink_task.h

#ifndef BLINK_TASK_H
#define BLINK_TASK_H

////////////////////////////////
///////  INCLUDE HEADERS  //////
////////////////////////////////

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "main_task.h"
#include "blink_task.h"

////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////



void blink_task_red(__unused void *params);
void blink_task_white(__unused void *params);
void blink_task_green(__unused void *params);
void blink_task_sig(__unused void *params);


#endif

