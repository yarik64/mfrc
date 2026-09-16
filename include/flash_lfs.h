// flash_lfs.h

#pragma once
#include "lfs.h"

extern lfs_t lfs;
extern const struct lfs_config cfg;
extern lfs_file_t file;

// #define PICO_FLASH_SIZE_BYTES 0x1000000

#define FS_SIZE         (512 * 1024)     // ← меняй под себя (кратно 4096)
#define FS_OFFSET       (PICO_FLASH_SIZE_BYTES - FS_SIZE)
#define FS_BLOCK_SIZE   FLASH_SECTOR_SIZE  // 4096
#define FS_BLOCK_COUNT  (FS_SIZE / FS_BLOCK_SIZE)

int littlefs_init(void);   // монтирует или форматирует
