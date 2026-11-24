// task_blink.h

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

#include "task_main.h"
#include "task_blink.h"

////////////////////////////////
///  END OF INCLUDE HEADERS  ///
////////////////////////////////



void task_blink_red(__unused void *params);
void task_blink_white(__unused void *params);
void task_blink_green(__unused void *params);
void task_blink_sig(__unused void *params);


#endif

