#ifndef HEX_H
#define HEX_H

#include <stdint.h>

/*
 * Parse an RGB hex color string into separate r, g, b bytes.
 * Accepted formats: "#RRGGBB", "0xRRGGBB", "0XRRGGBB", "RRGGBB".
 * Returns 0 on success, -1 on malformed input.
 */
int parse_hex_color(const char *s, uint8_t *r, uint8_t *g, uint8_t *b);

#endif
