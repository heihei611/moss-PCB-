#include "sensors.h"
#include "board.h"
#include "stm32f10x_adc.h"

static uint16_t adc_read_average(uint8_t channel)
{
    uint32_t sum = 0U;
    uint32_t timeout;
    uint8_t i;

    ADC_RegularChannelConfig(ADC1, channel, 1U, ADC_SampleTime_239Cycles5);
    for (i = 0U; i < 16U; i++) {
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);
        timeout = 100000U;
        while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET && timeout > 0U) {
            timeout--;
        }
        if (timeout > 0U) sum += ADC_GetConversionValue(ADC1);
    }
    return (uint16_t)(sum / 16U);
}

uint16_t Sensors_ReadSoilRaw(void) { return adc_read_average(SOIL_ADC_CHANNEL); }
uint16_t Sensors_ReadLightRaw(void) { return adc_read_average(LIGHT_ADC_CHANNEL); }

uint8_t Sensors_RawToPercent(uint16_t raw, uint16_t raw_zero, uint16_t raw_full)
{
    int32_t denominator = (int32_t)raw_full - (int32_t)raw_zero;
    int32_t percent;
    if (denominator == 0) return 0U;
    percent = ((int32_t)raw - (int32_t)raw_zero) * 100 / denominator;
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    return (uint8_t)percent;
}
