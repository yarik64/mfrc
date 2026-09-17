/* */

#ifndef MISC_FN_H
#define MISC_FN_H

#include "pico/stdlib.h"

void print_uid(uint8_t* uid);
int pico_led_init(void);
int blink_sig(int time);

#endif
