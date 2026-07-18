#include "detect.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/*
 * Sony vendor ID for USB/Bluetooth devices.
 */
#define SONY_VID 0x054C

/*
 * Known Sony DualShock 4 and wireless adapter product IDs.
 */
static const uint16_t known_pids[] = {
    0x05C4,  /* DS4 v1 (CUH-ZCT1x) */
    0x09CC,  /* DS4 v2 (CUH-ZCT2x) */
    0x0BA0,  /* Sony USB wireless adapter */
};

#define NUM_KNOWN_PIDS (sizeof(known_pids) / sizeof(known_pids[0]))

/*
 * Parse the HID_ID line from a uevent file.
 * Format: HID_ID=BBBB:VVVVVVVV:PPPPPPPP
 * All values are uppercase hexadecimal.
 * Returns 0 on success, -1 on parse failure.
 */
static int parse_hid_id(const char *line, int *bus, uint16_t *vendor, uint16_t *product) {
    unsigned long b, v, p;
    int n;

    /* Expected format: HID_ID=XXXX:XXXXXXXX:XXXXXXXX */
    n = sscanf(line, "HID_ID=%lx:%lx:%lx", &b, &v, &p);
    if (n != 3)
        return -1;

    *bus     = (int)b;
    *vendor  = (uint16_t)(v & 0xFFFF);
    *product = (uint16_t)(p & 0xFFFF);

    return 0;
}

/*
 * Check whether a product ID matches one of the known Sony DS4 controllers.
 */
static int is_known_product(uint16_t pid) {
    for (size_t i = 0; i < NUM_KNOWN_PIDS; i++) {
        if (known_pids[i] == pid)
            return 1;
    }
    return 0;
}

int detect_controllers(ps4_device_t *out, size_t max) {
    DIR            *dir;
    struct dirent  *entry;
    size_t          count = 0;
    char            uevent_path[256];
    char            line[256];
    FILE           *fp;
    int             bus;
    uint16_t        vendor, product;

    dir = opendir("/sys/class/hidraw");
    if (!dir) {
        /* If the directory doesn't exist, there are no hidraw devices at all */
        return 0;
    }

    while ((entry = readdir(dir)) != NULL && count < max) {
        /* Only consider entries starting with "hidraw" */
        if (strncmp(entry->d_name, "hidraw", 6) != 0)
            continue;

        /* Build path to the uevent file */
        snprintf(uevent_path, sizeof(uevent_path),
                 "/sys/class/hidraw/%s/device/uevent", entry->d_name);

        fp = fopen(uevent_path, "r");
        if (!fp)
            continue;  /* skip if we can't read uevent */

        bus     = 0;
        vendor  = 0;
        product = 0;

        while (fgets(line, sizeof(line), fp)) {
            if (strncmp(line, "HID_ID=", 7) == 0) {
                if (parse_hid_id(line, &bus, &vendor, &product) != 0)
                    break;  /* parse error, skip this device */
                break;      /* found HID_ID, no need to read more */
            }
        }
        fclose(fp);

        /* Match Sony DS4 controllers */
        if (vendor == SONY_VID && is_known_product(product)) {
            snprintf(out[count].path, sizeof(out[count].path),
                     "/dev/%s", entry->d_name);
            out[count].bus_type = bus;
            out[count].vendor   = vendor;
            out[count].product  = product;
            count++;
        }
    }

    closedir(dir);
    return (int)count;
}
