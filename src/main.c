#include <stdio.h>
#include <stdlib.h>
#include "hex.h"
#include "detect.h"
#include "ds4.h"

static void print_usage(const char *prog) {
    fprintf(stderr, "Usage: %s <hex-color>\n", prog);
    fprintf(stderr, "  hex-color: RRGGBB | #RRGGBB | 0xRRGGBB\n");
    fprintf(stderr, "  Example: %s ff0000    (red)\n", prog);
    fprintf(stderr, "           %s #00ff88   (cyan-green)\n", prog);
    fprintf(stderr, "           %s 0x123456  (blue-gray)\n", prog);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        print_usage(argv[0]);
        return 1;
    }

    uint8_t r, g, b;
    if (parse_hex_color(argv[1], &r, &g, &b) != 0) {
        fprintf(stderr, "ps4-colors: invalid hex color '%s'\n", argv[1]);
        print_usage(argv[0]);
        return 1;
    }

    ps4_device_t devs[MAX_DEVICES];
    int n = detect_controllers(devs, MAX_DEVICES);
    if (n < 0) {
        fprintf(stderr, "ps4-colors: error scanning for controllers\n");
        return 3;
    }
    if (n == 0) {
        fprintf(stderr, "ps4-colors: no PS4 controllers detected\n");
        return 2;
    }

    int ok = 0;
    for (int i = 0; i < n; i++) {
        if (ds4_set_lightbar(&devs[i], r, g, b) == 0) {
            printf("set %s (%s) -> #%02X%02X%02X\n",
                   devs[i].path,
                   devs[i].bus_type == BUS_BT ? "bt" : "usb",
                   r, g, b);
            ok++;
        }
    }

    return ok > 0 ? 0 : 3;
}
