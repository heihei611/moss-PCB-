#ifndef __STM32F10X_TIM_H
#define __STM32F10X_TIM_H

#include "stm32f10x.h"

#define TIM_CounterMode_Up                0x0000U
#define TIM_CKD_DIV1                      0x0000U
#define TIM_OCMode_PWM1                   0x0060U
#define TIM_OutputState_Enable            0x0001U
#define TIM_OCPolarity_High               0x0000U
#define TIM_OCPreload_Enable              0x0008U

typedef struct {
    uint16_t TIM_Prescaler;
    uint16_t TIM_CounterMode;
    uint32_t TIM_Period;
    uint16_t TIM_ClockDivision;
    uint8_t TIM_RepetitionCounter;
} TIM_TimeBaseInitTypeDef;

typedef struct {
    uint16_t TIM_OCMode;
    uint16_t TIM_OutputState;
    uint16_t TIM_OutputNState;
    uint32_t TIM_Pulse;
    uint16_t TIM_OCPolarity;
    uint16_t TIM_OCNPolarity;
    uint16_t TIM_OCIdleState;
    uint16_t TIM_OCNIdleState;
} TIM_OCInitTypeDef;

void TIM_TimeBaseInit(TIM_TypeDef *tim, TIM_TimeBaseInitTypeDef *init);
void TIM_OC1Init(TIM_TypeDef *tim, TIM_OCInitTypeDef *init);
void TIM_OC4Init(TIM_TypeDef *tim, TIM_OCInitTypeDef *init);
void TIM_OC1PreloadConfig(TIM_TypeDef *tim, uint16_t preload);
void TIM_OC4PreloadConfig(TIM_TypeDef *tim, uint16_t preload);
void TIM_ARRPreloadConfig(TIM_TypeDef *tim, FunctionalState state);
void TIM_Cmd(TIM_TypeDef *tim, FunctionalState state);
void TIM_CtrlPWMOutputs(TIM_TypeDef *tim, FunctionalState state);
void TIM_SetCompare1(TIM_TypeDef *tim, uint16_t compare);
void TIM_SetCompare4(TIM_TypeDef *tim, uint16_t compare);
void TIM_SetCounter(TIM_TypeDef *tim, uint16_t counter);
uint16_t TIM_GetCounter(TIM_TypeDef *tim);

#endif
