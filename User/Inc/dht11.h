#ifndef DHT11_H
#define DHT11_H

#include <stdint.h>

typedef struct {
    uint8_t humidity_integer;
    uint8_t humidity_decimal;
    uint8_t temperature_integer;
    uint8_t temperature_decimal;
} DHT11_Data;

enum {
    DHT11_ERROR_NONE = 0U,
    DHT11_ERROR_RESPONSE_TIMEOUT = 1U,
    DHT11_ERROR_DATA_TIMEOUT = 2U,
    DHT11_ERROR_CHECKSUM = 3U,
    DHT11_ERROR_ZERO_FRAME = 4U,
    DHT11_ERROR_RANGE = 5U
};

extern volatile uint8_t g_dht_raw[5];
extern volatile uint8_t g_dht_error;

uint8_t DHT11_Read(DHT11_Data *data);

#endif
