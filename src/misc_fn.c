// misc_fn.c

#include "misc_fn.h"
#include "task_macro_user.h"

#include "stdio.h"
#include "pico/stdlib.h"

void print_uid(uint8_t* uid) {
	printf("print uid: UID:= ");
	for (int i=0; i<4;  i++)  printf("%x ", uid[i]);
	printf("\n");
}


// Perform initialisation
int pico_led_init(void) {
    gpio_init(   PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    gpio_init(   RELAY_PIN);
    gpio_set_dir(RELAY_PIN, GPIO_OUT);
    return 0;
}

int blink_sig(int time) {
    int p = PICO_DEFAULT_LED_PIN;
	for(int i=0; i<1; i++) {
	    gpio_put(p, 1);
	    sleep_ms(time);
	    gpio_put(p, 0);
	    sleep_ms(time);
	    gpio_put(p, 1);
	    sleep_ms(time);
	    gpio_put(p, 0);
	}
}

