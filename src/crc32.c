#include "crc32.h"

/*
 * Lookup table for reflected CRC-32 using polynomial 0xEDB88320.
 * Initialized at first call via the `init` flag.
 */
static uint32_t crc32_table[256];
static int      crc32_init_done = 0;

static void crc32_init(void) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t crc = i;
        for (int j = 0; j < 8; j++) {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc >>= 1;
        }
        crc32_table[i] = crc;
    }
    crc32_init_done = 1;
}

uint32_t crc32_le(uint32_t crc, const uint8_t *buf, size_t len) {
    if (!crc32_init_done)
        crc32_init();

    for (size_t i = 0; i < len; i++) {
        crc = crc32_table[(crc ^ buf[i]) & 0xFF] ^ (crc >> 8);
    }
    return crc;
}
