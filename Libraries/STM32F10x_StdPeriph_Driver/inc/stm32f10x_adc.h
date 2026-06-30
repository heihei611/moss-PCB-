#ifndef __STM32F10X_ADC_H
#define __STM32F10X_ADC_H

#include "stm32f10x.h"

#define ADC_Mode_Independent              0x00000000U
#define ADC_ExternalTrigConv_None         0x000E0000U
#define ADC_DataAlign_Right               0x00000000U
#define ADC_Channel_5                     5U
#define ADC_Channel_6                     6U
#define ADC_SampleTime_239Cycles5         7U
#define ADC_FLAG_EOC                      ADC_SR_EOC

typedef struct {
    uint32_t ADC_Mode;
    FunctionalState ADC_ScanConvMode;
    FunctionalState ADC_ContinuousConvMode;
    uint32_t ADC_ExternalTrigConv;
    uint32_t ADC_DataAlign;
    uint8_t ADC_NbrOfChannel;
} ADC_InitTypeDef;

void ADC_Init(ADC_TypeDef *adc, ADC_InitTypeDef *init);
void ADC_Cmd(ADC_TypeDef *adc, FunctionalState state);
void ADC_ResetCalibration(ADC_TypeDef *adc);
FlagStatus ADC_GetResetCalibrationStatus(ADC_TypeDef *adc);
void ADC_StartCalibration(ADC_TypeDef *adc);
FlagStatus ADC_GetCalibrationStatus(ADC_TypeDef *adc);
void ADC_RegularChannelConfig(ADC_TypeDef *adc, uint8_t channel, uint8_t rank, uint8_t sample_time);
void ADC_SoftwareStartConvCmd(ADC_TypeDef *adc, FunctionalState state);
FlagStatus ADC_GetFlagStatus(ADC_TypeDef *adc, uint8_t flag);
uint16_t ADC_GetConversionValue(ADC_TypeDef *adc);

#endif
