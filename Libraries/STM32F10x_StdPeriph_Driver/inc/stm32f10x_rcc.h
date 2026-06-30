#ifndef __STM32F10X_RCC_H
#define __STM32F10X_RCC_H

#include "stm32f10x.h"

#define RCC_APB2Periph_AFIO       RCC_APB2ENR_AFIOEN
#define RCC_APB2Periph_GPIOA      RCC_APB2ENR_IOPAEN
#define RCC_APB2Periph_GPIOB      RCC_APB2ENR_IOPBEN
#define RCC_APB2Periph_GPIOC      RCC_APB2ENR_IOPCEN
#define RCC_APB2Periph_ADC1       RCC_APB2ENR_ADC1EN
#define RCC_APB2Periph_TIM1       RCC_APB2ENR_TIM1EN
#define RCC_APB2Periph_USART1     RCC_APB2ENR_USART1EN

#define RCC_APB1Periph_TIM2       RCC_APB1ENR_TIM2EN
#define RCC_APB1Periph_I2C1       RCC_APB1ENR_I2C1EN
#define RCC_APB1Periph_USART3     RCC_APB1ENR_USART3EN

#define RCC_PCLK2_Div6            RCC_CFGR_ADCPRE_DIV6

typedef struct {
    uint32_t SYSCLK_Frequency;
    uint32_t HCLK_Frequency;
    uint32_t PCLK1_Frequency;
    uint32_t PCLK2_Frequency;
    uint32_t ADCCLK_Frequency;
} RCC_ClocksTypeDef;

void RCC_APB2PeriphClockCmd(uint32_t periph, FunctionalState state);
void RCC_APB1PeriphClockCmd(uint32_t periph, FunctionalState state);
void RCC_ADCCLKConfig(uint32_t divider);
void RCC_GetClocksFreq(RCC_ClocksTypeDef *clocks);

#endif
