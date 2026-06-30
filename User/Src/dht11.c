#include "dht11.h"
#include "board.h"
#include "delay.h"
#include "stm32f10x_gpio.h"

volatile uint8_t g_dht_raw[5];
volatile uint8_t g_dht_error;

static void dht_output_open_drain(void)
{
    GPIO_InitTypeDef gpio;
    gpio.GPIO_Pin = DHT11_PIN;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_Init(DHT11_PORT, &gpio);
}

static void dht_input_floating(void)
{
    GPIO_InitTypeDef gpio;
    gpio.GPIO_Pin = DHT11_PIN;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(DHT11_PORT, &gpio);
}

static uint8_t wait_while(BitAction state, uint16_t timeout_us)
{
    uint16_t elapsed = 0U;
    while (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN) == state) {
        Delay_us(1U);
        if (++elapsed >= timeout_us) return 0U;
    }
    return 1U;
}

static uint8_t read_byte(uint8_t *value)
{
    uint8_t i;
    uint8_t result = 0U;
    for (i = 0U; i < 8U; i++) {
        if (!wait_while(Bit_RESET, 90U)) return 0U;
        /*
         * The project currently runs from HSI 8 MHz with a finite CPU-loop
         * delay. 55 requested microseconds places the actual sample near the
         * middle of the DHT11 high pulse.
         */
        Delay_us(55U);
        result <<= 1U;
        if (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN) == Bit_SET) result |= 1U;
        if (!wait_while(Bit_SET, 100U)) return 0U;
    }
    *value = result;
    return 1U;
}

uint8_t DHT11_Read(DHT11_Data *data)
{
    uint8_t bytes[5] = {0U};
    uint8_t i;

    g_dht_error = DHT11_ERROR_NONE;
    for (i = 0U; i < 5U; i++) g_dht_raw[i] = 0U;

    dht_output_open_drain();
    GPIO_ResetBits(DHT11_PORT, DHT11_PIN);
    Delay_ms(30U);
    dht_input_floating();
    Delay_us(30U);

    if (!wait_while(Bit_SET, 100U) ||
        !wait_while(Bit_RESET, 100U) ||
        !wait_while(Bit_SET, 100U)) {
        g_dht_error = DHT11_ERROR_RESPONSE_TIMEOUT;
        return 0U;
    }

    for (i = 0U; i < 5U; i++) {
        if (!read_byte(&bytes[i])) {
            g_dht_error = DHT11_ERROR_DATA_TIMEOUT;
            return 0U;
        }
        g_dht_raw[i] = bytes[i];
    }
    if ((uint8_t)(bytes[0] + bytes[1] + bytes[2] + bytes[3]) != bytes[4]) {
        g_dht_error = DHT11_ERROR_CHECKSUM;
        return 0U;
    }
    if ((bytes[0] | bytes[1] | bytes[2] | bytes[3] | bytes[4]) == 0U) {
        g_dht_error = DHT11_ERROR_ZERO_FRAME;
        return 0U;
    }
    if (bytes[0] > 100U || bytes[2] > 80U) {
        g_dht_error = DHT11_ERROR_RANGE;
        return 0U;
    }

    data->humidity_integer = bytes[0];
    data->humidity_decimal = bytes[1];
    data->temperature_integer = bytes[2];
    data->temperature_decimal = bytes[3];
    return 1U;
}
