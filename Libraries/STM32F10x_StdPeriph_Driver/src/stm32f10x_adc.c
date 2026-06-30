#include "stm32f10x_adc.h"

void ADC_Init(ADC_TypeDef *adc, ADC_InitTypeDef *init)
{
    adc->CR1 = init->ADC_Mode;
    adc->CR2 = init->ADC_ExternalTrigConv | init->ADC_DataAlign;
    if (init->ADC_ContinuousConvMode != DISABLE) adc->CR2 |= ADC_CR2_CONT;
    if (init->ADC_ScanConvMode != DISABLE) adc->CR1 |= ADC_CR1_SCAN;
    adc->SQR1 = ((uint32_t)(init->ADC_NbrOfChannel - 1U) << 20);
}

void ADC_Cmd(ADC_TypeDef *adc, FunctionalState state)
{
    if (state != DISABLE) adc->CR2 |= ADC_CR2_ADON;
    else adc->CR2 &= ~ADC_CR2_ADON;
}

void ADC_ResetCalibration(ADC_TypeDef *adc) { adc->CR2 |= ADC_CR2_RSTCAL; }
FlagStatus ADC_GetResetCalibrationStatus(ADC_TypeDef *adc) { return (adc->CR2 & ADC_CR2_RSTCAL) ? SET : RESET; }
void ADC_StartCalibration(ADC_TypeDef *adc) { adc->CR2 |= ADC_CR2_CAL; }
FlagStatus ADC_GetCalibrationStatus(ADC_TypeDef *adc) { return (adc->CR2 & ADC_CR2_CAL) ? SET : RESET; }

void ADC_RegularChannelConfig(ADC_TypeDef *adc, uint8_t channel, uint8_t rank, uint8_t sample_time)
{
    uint32_t shift;
    (void)rank;
    adc->SQR3 = channel;
    if (channel <= 9U) {
        shift = (uint32_t)channel * 3U;
        adc->SMPR2 = (adc->SMPR2 & ~(7U << shift)) | ((uint32_t)sample_time << shift);
    } else {
        shift = ((uint32_t)channel - 10U) * 3U;
        adc->SMPR1 = (adc->SMPR1 & ~(7U << shift)) | ((uint32_t)sample_time << shift);
    }
}

void ADC_SoftwareStartConvCmd(ADC_TypeDef *adc, FunctionalState state)
{
    if (state != DISABLE) adc->CR2 |= ADC_CR2_EXTTRIG | ADC_CR2_SWSTART;
}

FlagStatus ADC_GetFlagStatus(ADC_TypeDef *adc, uint8_t flag)
{
    return ((adc->SR & flag) != 0U) ? SET : RESET;
}

uint16_t ADC_GetConversionValue(ADC_TypeDef *adc) { return (uint16_t)adc->DR; }
