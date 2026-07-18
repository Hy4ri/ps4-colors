#include "hex.h"
#include <string.h>
#include <ctype.h>

/*
 * Convert a single hex character [0-9a-fA-F] to its numeric value.
 * Returns 0-15 on success, -1 on invalid character.
 */
static int hex_char_val(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

int parse_hex_color(const char *s, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (!s || !*s)
        return -1;

    size_t len = strlen(s);

    /* Strip optional "#" prefix */
    if (s[0] == '#') {
        s++;
        len--;
    }
    /* Strip optional "0x" or "0X" prefix */
    else if (len >= 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        s += 2;
        len -= 2;
    }

    /* Must be exactly 6 hex characters */
    if (len != 6)
        return -1;

    int hi, lo;
    int val[3];

    for (int i = 0; i < 3; i++) {
        hi = hex_char_val(s[i * 2]);
        lo = hex_char_val(s[i * 2 + 1]);
        if (hi < 0 || lo < 0)
            return -1;
        val[i] = (hi << 4) | lo;
    }

    *r = (uint8_t)val[0];
    *g = (uint8_t)val[1];
    *b = (uint8_t)val[2];

    return 0;
}
