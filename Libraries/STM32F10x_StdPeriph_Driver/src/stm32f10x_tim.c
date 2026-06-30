#include "stm32f10x_tim.h"

void TIM_TimeBaseInit(TIM_TypeDef *tim, TIM_TimeBaseInitTypeDef *init)
{
    tim->CR1 = init->TIM_CounterMode | init->TIM_ClockDivision;
    tim->PSC = init->TIM_Prescaler;
    tim->ARR = init->TIM_Period;
    tim->RCR = init->TIM_RepetitionCounter;
    tim->EGR = TIM_EGR_UG;
}

void TIM_OC1Init(TIM_TypeDef *tim, TIM_OCInitTypeDef *init)
{
    tim->CCMR1 = (tim->CCMR1 & ~TIM_CCMR1_OC1M) | init->TIM_OCMode;
    tim->CCR1 = init->TIM_Pulse;
    if (init->TIM_OutputState != 0U) tim->CCER |= TIM_CCER_CC1E;
    if (init->TIM_OCPolarity != 0U) tim->CCER |= TIM_CCER_CC1P;
}

void TIM_OC4Init(TIM_TypeDef *tim, TIM_OCInitTypeDef *init)
{
    tim->CCMR2 = (tim->CCMR2 & ~TIM_CCMR2_OC4M) | ((uint32_t)init->TIM_OCMode << 8);
    tim->CCR4 = init->TIM_Pulse;
    if (init->TIM_OutputState != 0U) tim->CCER |= TIM_CCER_CC4E;
    if (init->TIM_OCPolarity != 0U) tim->CCER |= TIM_CCER_CC4P;
}

void TIM_OC1PreloadConfig(TIM_TypeDef *tim, uint16_t preload)
{
    if (preload != 0U) tim->CCMR1 |= TIM_CCMR1_OC1PE;
    else tim->CCMR1 &= ~TIM_CCMR1_OC1PE;
}

void TIM_OC4PreloadConfig(TIM_TypeDef *tim, uint16_t preload)
{
    if (preload != 0U) tim->CCMR2 |= TIM_CCMR2_OC4PE;
    else tim->CCMR2 &= ~TIM_CCMR2_OC4PE;
}

void TIM_ARRPreloadConfig(TIM_TypeDef *tim, FunctionalState state)
{
    if (state != DISABLE) tim->CR1 |= TIM_CR1_ARPE;
    else tim->CR1 &= ~TIM_CR1_ARPE;
}

void TIM_Cmd(TIM_TypeDef *tim, FunctionalState state)
{
    if (state != DISABLE) tim->CR1 |= TIM_CR1_CEN;
    else tim->CR1 &= ~TIM_CR1_CEN;
}

void TIM_CtrlPWMOutputs(TIM_TypeDef *tim, FunctionalState state)
{
    if (state != DISABLE) tim->BDTR |= TIM_BDTR_MOE;
    else tim->BDTR &= ~TIM_BDTR_MOE;
}

void TIM_SetCompare1(TIM_TypeDef *tim, uint16_t compare) { tim->CCR1 = compare; }
void TIM_SetCompare4(TIM_TypeDef *tim, uint16_t compare) { tim->CCR4 = compare; }
void TIM_SetCounter(TIM_TypeDef *tim, uint16_t counter) { tim->CNT = counter; }
uint16_t TIM_GetCounter(TIM_TypeDef *tim) { return (uint16_t)tim->CNT; }
