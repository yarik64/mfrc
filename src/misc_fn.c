// misc_fn.c

#include "misc_fn.h"

#include "stdio.h"
#include "pico/stdlib.h"

void print_uid(uint8_t* uid) {
	printf("print uid: UID:= ");
	for (int i=0; i<4;  i++)  printf("%x ", uid[i]);
	printf("\n");
}

