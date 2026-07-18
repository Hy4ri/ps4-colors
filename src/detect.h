#ifndef DETECT_H
#define DETECT_H

#include <stdint.h>
#include <stddef.h>

/* Maximum number of controllers we can detect in one scan */
#define MAX_DEVICES 16

/* Bus type constants matching /sys/class/hidraw/.../uevent */
#define BUS_USB 0x0003
#define BUS_BT  0x0005

typedef struct {
    char     path[32];     /* "/dev/hidrawN" */
    int      bus_type;     /* 0x0003 = USB, 0x0005 = Bluetooth */
    uint16_t vendor;
    uint16_t product;
} ps4_device_t;

/*
 * Scan /sys/class/hidraw/ for Sony DualShock 4 / wireless adapter devices.
 * Populates the out array and returns the number found (or 0).
 * Never returns more than max entries.
 */
int detect_controllers(ps4_device_t *out, size_t max);

#endif
