#ifndef DS4_H
#define DS4_H

#include "detect.h"

/*
 * Set the DS4 lightbar color for a given controller device.
 * Opens the hidraw device, writes the appropriate output report
 * (USB or Bluetooth depending on bus_type), and closes it.
 * Returns 0 on success, -1 on failure (details printed to stderr).
 */
int ds4_set_lightbar(const ps4_device_t *dev, uint8_t r, uint8_t g, uint8_t b);

#endif
