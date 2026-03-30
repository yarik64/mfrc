// auth_task.c

#include "auth_task.h"
#include "proc_communication.h"

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"


#include "hardware/pwm.h"
#include "hardware/spi.h"

#include "lfs.h"
#include "flash_lfs.h"



/////////////////////////////////////////////////
///////////////    OF FILE READ   ///////////////
/////////////////////////////////////////////////
// lfs_t lfs; 
// struct lfs_config cfg;
uint8_t  tag1[] = {0x1b, 0x43, 0x90, 0x6f};
uint8_t  tag2[] = {0x73, 0xa6, 0x8a, 0x35};

uint8_t* tags[] = {};

bool master_card = false;
lfs_file_t file;

TimerHandle_t xMCTimer = NULL;



int cards_read(void) {
	lfs_file_t file;
    int err;

    printf("Cards reading beginning!!!\n");

    err = lfs_mount(&lfs, &cfg);
    if (err) {
        printf("Ошибка монтирования ФС: %d\n", err);
		lfs_format(&lfs, &cfg);
        lfs_mount(&lfs, &cfg);
    }

    err = lfs_file_open(&lfs, &file, "cards.list", LFS_O_RDONLY);
    if (err < 0) {
        printf("Ошибка открытия файла: %d\n", err);
        return -1;
    }

    lfs_soff_t size = lfs_file_size(&lfs, &file);
    if (size < 0) {
        printf("Ошибка получения размера файла\n");
        lfs_file_close(&lfs, &file);
        return -1;
    }

    printf("Размер cards.list: %ld байт\n", (long)size);

    *tags = malloc(size);
	printf("cards_read: %ld bytes allocated\n", size);
    if (!tags) {
        printf("Ошибка выделения памяти\n");
        lfs_file_close(&lfs, &file);
        return -1;
    }

    // === Читаем весь файл за один раз ===
    lfs_ssize_t bytes_read = lfs_file_read(&lfs, &file, &tags, size);
	for(int i = 0; i < size / sizeof(tags[0]); i++) {
		lfs_file_read(&lfs, &file, tags[i], sizeof(tags[0]));
		printf("i:= %i  ", i);
		print_uid(&tags[i]);
	}
    if (bytes_read < 0) {
        printf("Ошибка чтения файла: %ld\n", (long)bytes_read);
        free(tags);
        lfs_file_close(&lfs, &file);
        return -1;
    }

    // Закрываем файл
    lfs_file_close(&lfs, &file);

    printf("Содержимое файла:\n");
	for(int i = 0; i < sizeof(*tags)/sizeof(*tags[0]) + 1; i++) {
		printf("#%i: ", i);
		print_uid(&tags[i]);
	}

    // free(tags);

    return 0;
}
/////////////////////////////////////////////////
///////////////  END OF FILE READ ///////////////
/////////////////////////////////////////////////
bool rfid_auth(uint8_t* uid) {
	printf("rfid_auth: beginning.\n");
	printf("size: tags=%i, tags[0]=%i\n", sizeof(*tags), sizeof(*tags[0]));
	for(int i = 0; i < sizeof(*tags) / sizeof(*tags[0]); i++) {
		print_uid(&tags[i]);
	}

	for(int i = 0; i < sizeof(*tags) / sizeof(*tags[0]); i++ ) {
		printf("rfid_auth: uid compare...  ");
		print_uid(&tags[i]);
		print_uid(uid);
		if(memcmp(uid, &tags[i], sizeof(tags[0])) == 0) {
			if(master_card) {
				int err;
				err = lfs_file_open(&lfs, &file, "cards.list", LFS_O_RDWR | LFS_O_CREAT);
    			if (err < 0) {
        			printf("Ошибка открытия файла: %d\n", err);
        			return -1;
    			}
				lfs_file_seek(&lfs, &file, sizeof(tags[0]) *(i-1), LFS_SEEK_SET);
				if(lfs_file_write(&lfs, &file, uid, sizeof(uid))) {
						printf("rfid_auth: uid writed\n");
				}
				lfs_file_close(&lfs, &file);
			} else {
				return true;
			}
		}
	}
	if (master_card) {
		printf("rfid_auth: Master Card Mode.\n");
		printf("rfid_auth: Trying to write card to flash.\n");
		int err;
		err = lfs_file_open(&lfs, &file, "cards.list", LFS_O_APPEND | LFS_O_CREAT | LFS_O_WRONLY);
    	if (err < 0) {
    		printf("Ошибка открытия файла: %d\n", err);
    		return -1;
    	}
		lfs_file_write(&lfs, &file, uid, sizeof(uid));
		lfs_file_close(&lfs, &file);
		master_card = false;

	}
	return false;
}



void vMCTimerCallback( TimerHandle_t xTimer )
{
    // Получаем ID таймера (если нужно различать таймеры)
    uint32_t ulTimerID = ( uint32_t ) pvTimerGetTimerID( xTimer );
    
    // Переключаем светодиод (неблокирующая операция)
	gpio_put(RELAY_PIN, 1);
	gpio_put(PICO_DEFAULT_LED_PIN, 0);
	printf("MC is closed now!!!\n");
	master_card = false;
	cards_read();
    // Можно отправить сообщение в очередь для задачи обработки
    // xQueueSend(xQueue, &data, 0); 
}


void auth_task(__unused void *params) {
    uint8_t uid[4] = {0, 0, 0, 0};
    printf("auth task starts\n");

    littlefs_init();
	cards_read();
	xMCTimer = xTimerCreate(
    							"MCTimer",
    							pdMS_TO_TICKS(10000),
    							pdFALSE, 
    							(void *) 123,
    							vMCTimerCallback);
	if (xMCTimer) printf("xMCTimer created!!!\n");
	else printf("xMCTimer creation failed!!!\n");


    for(;;) {
		///  my code here  ///
		if (xQueueReceive(xRfidQueue, &uid, portMAX_DELAY) == pdPASS) {
            // Данные получены, можно обрабатывать
            printf("Получено: ", uid);
			// for(int i = 0; i < 4; i++) { printf("%x ", uid[i]); }
			// print_uid(uid);
			if(rfid_auth(uid)) {
				printf("Authentication Success\n\r");
				xSemaphoreGive(xAuthSemaphore);
			} else {
				if ((memcmp(uid, tag1, sizeof(tag1)) == 0) ||
					(memcmp(uid, tag2, sizeof(tag2)) == 0)) {
					printf("This is Master Card!!!\n");
					master_card = true;
					if( xTimerStart( xMCTimer, 0 ) != pdPASS ) {
						printf("Door timer error!!!\n");
					}
				} else {
					printf("Authentication Failed\n");
					blink_sig(500);
				}
			}
        }
		/// end of my code ///
    }
}

