// flash_lfs.c

#include "flash_lfs.h"
#include "pico/stdlib.h"
#include "hardware/flash.h"
#include "hardware/sync.h"

// Функции записи/стирания должны быть вне XIP!
static int __not_in_flash_func(lfs_flash_read)(const struct lfs_config *c,
    lfs_block_t block, lfs_off_t off, void *buffer, lfs_size_t size)
{
    uint32_t addr = FS_OFFSET + block * c->block_size + off;
    memcpy(buffer, (void*)(XIP_NOCACHE_NOALLOC_BASE + addr), size);
    return LFS_ERR_OK;
}

static int __not_in_flash_func(lfs_flash_prog)(const struct lfs_config *c,
    lfs_block_t block, lfs_off_t off, const void *buffer, lfs_size_t size)
{
    uint32_t addr = FS_OFFSET + block * c->block_size + off;
    uint32_t ints = save_and_disable_interrupts();
    flash_range_program(addr, buffer, size);
    restore_interrupts(ints);
    return LFS_ERR_OK;
}

static int __not_in_flash_func(lfs_flash_erase)(const struct lfs_config *c, lfs_block_t block)
{
    uint32_t addr = FS_OFFSET + block * c->block_size;
    uint32_t ints = save_and_disable_interrupts();
    flash_range_erase(addr, c->block_size);
    restore_interrupts(ints);
    return LFS_ERR_OK;
}

static int lfs_flash_sync(const struct lfs_config *c)
{
    return LFS_ERR_OK;
}

// ==================== КОНФИГ ====================
const struct lfs_config cfg = {
    .read  = lfs_flash_read,
    .prog  = lfs_flash_prog,
    .erase = lfs_flash_erase,
    .sync  = lfs_flash_sync,

    .read_size      = 16,
    .prog_size      = FLASH_PAGE_SIZE,      // 256
    .block_size     = FLASH_SECTOR_SIZE,    // 4096
    .block_count    = FS_BLOCK_COUNT,

    .cache_size     = 1024,                 // можно 4096
    .lookahead_size = 64,
    .block_cycles   = 500,                  // wear-leveling
};

lfs_t lfs;

int littlefs_init(void)
{
    int err = lfs_mount(&lfs, &cfg);
    if (err) {
        printf("LittleFS не смонтирован → форматируем...\n");
        err = lfs_format(&lfs, &cfg);
        if (err) return err;
        err = lfs_mount(&lfs, &cfg);
    } else {
		 printf("LittleFS смонтирован.\n");
	}
    return err;
}
