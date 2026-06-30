#ifndef SENSORS_H
#define SENSORS_H

#include <stdint.h>

uint16_t Sensors_ReadSoilRaw(void);
uint16_t Sensors_ReadLightRaw(void);
uint8_t Sensors_RawToPercent(uint16_t raw, uint16_t raw_zero, uint16_t raw_full);

#endif
