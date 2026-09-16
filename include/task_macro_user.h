////////////////////////////////
///////  DEFINE  MACROS  ///////
////////////////////////////////


// priorities of our threads - higher numbers are higher priority
#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 2UL )
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 1UL )
#define RFID_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1ul )
#define WORKER_TASK_PRIORITY    ( tskIDLE_PRIORITY + 4UL )

// stack sizes of our threads in words (4 bytes)
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define WORKER_TASK_STACK_SIZE configMINIMAL_STACK_SIZE


#ifndef RELAY_PIN
#define RELAY_PIN 29
#endif
////////////////////////////////
////  END OF DEFINE MACROS  ////
////////////////////////////////


int blink_sig(int time);

