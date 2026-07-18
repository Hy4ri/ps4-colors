#include "ds4.h"
#include "crc32.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

/*
 * DS4 output report protocol constants derived from
 * drivers/hid/hid-playstation.c in the Linux kernel.
 */

/* Report IDs */
#define DS4_USB_REPORT_ID  0x05
#define DS4_BT_REPORT_ID   0x11

/* Total output report sizes */
#define DS4_USB_REPORT_LEN  32
#define DS4_BT_REPORT_LEN   78

/* Offset of the common 10-byte struct within each report type */
#define DS4_USB_COMMON_OFFSET  1   /* after report_id */
#define DS4_BT_COMMON_OFFSET   3   /* after report_id + hw_control + audio_control */

/* Valid flag: LED color is set when this bit is on */
#define DS4_OUTPUT_VALID_FLAG0_LED  0x02

/* Bluetooth hw_control byte: HID enabled + CRC enabled + 4ms poll rate */
#define DS4_BT_HW_CONTROL  0xC4

/* CRC32 seed byte used by the DS4 Bluetooth protocol */
#define PS_OUTPUT_CRC32_SEED  0xA2

/* Offsets within the common 10-byte struct */
#define COMMON_LIGHTBAR_R  5
#define COMMON_LIGHTBAR_G  6
#define COMMON_LIGHTBAR_B  7
#define COMMON_VALID_FLAG0 0

/*
 * Compute and write the Bluetooth CRC32 at the end of a BT output report.
 * The CRC covers bytes 0..73 (all 74 bytes before the CRC field).
 */
static void ds4_bt_set_crc(uint8_t *buf) {
    uint8_t seed = PS_OUTPUT_CRC32_SEED;
    uint32_t crc;

    crc = crc32_le(0xFFFFFFFF, &seed, 1);
    crc = ~crc32_le(crc, buf, DS4_BT_REPORT_LEN - 4);

    buf[74] = (uint8_t)(crc & 0xFF);
    buf[75] = (uint8_t)((crc >> 8) & 0xFF);
    buf[76] = (uint8_t)((crc >> 16) & 0xFF);
    buf[77] = (uint8_t)((crc >> 24) & 0xFF);
}

int ds4_set_lightbar(const ps4_device_t *dev, uint8_t r, uint8_t g, uint8_t b) {
    int     fd;
    int     common_offset;
    size_t  report_len;
    uint8_t buf[DS4_BT_REPORT_LEN];  /* sized for the larger BT report */
    int     ret = -1;

    /* Zero out the buffer — all reserved bytes are 0x00 */
    memset(buf, 0, sizeof(buf));

    if (dev->bus_type == BUS_BT) {
        /* Bluetooth report layout */
        buf[0] = DS4_BT_REPORT_ID;       /* report_id */
        buf[1] = DS4_BT_HW_CONTROL;      /* hw_control (0xC4) */
        buf[2] = 0x00;                   /* audio_control */
        common_offset = DS4_BT_COMMON_OFFSET;
        report_len    = DS4_BT_REPORT_LEN;
    } else {
        /* USB report layout (includes USB wired case) */
        buf[0] = DS4_USB_REPORT_ID;      /* report_id */
        common_offset = DS4_USB_COMMON_OFFSET;
        report_len    = DS4_USB_REPORT_LEN;
    }

    /* Fill in the common struct: valid_flag0 with LED flag */
    buf[common_offset + COMMON_VALID_FLAG0] = DS4_OUTPUT_VALID_FLAG0_LED;
    buf[common_offset + COMMON_LIGHTBAR_R]  = r;
    buf[common_offset + COMMON_LIGHTBAR_G]  = g;
    buf[common_offset + COMMON_LIGHTBAR_B]  = b;

    /* Compute Bluetooth CRC if needed */
    if (dev->bus_type == BUS_BT) {
        ds4_bt_set_crc(buf);
    }

    /* Open the hidraw device for writing */
    fd = open(dev->path, O_WRONLY);
    if (fd < 0) {
        fprintf(stderr, "ps4-colors: %s: %s\n", dev->path, strerror(errno));
        return -1;
    }

    /* Write the output report */
    if (write(fd, buf, report_len) != (ssize_t)report_len) {
        fprintf(stderr, "ps4-colors: %s: write: %s\n", dev->path, strerror(errno));
        goto out;
    }

    ret = 0;

out:
    close(fd);
    return ret;
}
