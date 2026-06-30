#include "stm32f10x_rcc.h"

void RCC_APB2PeriphClockCmd(uint32_t periph, FunctionalState state)
{
    if (state != DISABLE) RCC->APB2ENR |= periph;
    else RCC->APB2ENR &= ~periph;
}

void RCC_APB1PeriphClockCmd(uint32_t periph, FunctionalState state)
{
    if (state != DISABLE) RCC->APB1ENR |= periph;
    else RCC->APB1ENR &= ~periph;
}

void RCC_ADCCLKConfig(uint32_t divider)
{
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_ADCPRE) | divider;
}

void RCC_GetClocksFreq(RCC_ClocksTypeDef *clocks)
{
    clocks->SYSCLK_Frequency = SystemCoreClock;
    clocks->HCLK_Frequency = SystemCoreClock;
    clocks->PCLK1_Frequency = SystemCoreClock;
    clocks->PCLK2_Frequency = SystemCoreClock;
    clocks->ADCCLK_Frequency = SystemCoreClock / 6U;
}
