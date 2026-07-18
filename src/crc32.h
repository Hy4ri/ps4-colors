#ifndef CRC32_H
#define CRC32_H

#include <stdint.h>
#include <stddef.h>

/*
 * Compute CRC-32 (IEEE 802.3 / zlib) over a buffer.
 * Call with crc=0xFFFFFFFF to start a new checksum.
 * XOR the result with 0xFFFFFFFF to get the final CRC-32 value.
 *
 * This is the reflected (little-endian) variant using polynomial 0xEDB88320.
 */
uint32_t crc32_le(uint32_t crc, const uint8_t *buf, size_t len);

#endif
