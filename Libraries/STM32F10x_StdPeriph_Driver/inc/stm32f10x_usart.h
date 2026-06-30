#ifndef __STM32F10X_USART_H
#define __STM32F10X_USART_H

#include "stm32f10x.h"

#define USART_WordLength_8b           0x0000U
#define USART_StopBits_1              0x0000U
#define USART_Parity_No               0x0000U
#define USART_HardwareFlowControl_None 0x0000U
#define USART_Mode_Rx                 USART_CR1_RE
#define USART_Mode_Tx                 USART_CR1_TE
#define USART_FLAG_RXNE               USART_SR_RXNE
#define USART_FLAG_TXE                USART_SR_TXE

typedef struct {
    uint32_t USART_BaudRate;
    uint16_t USART_WordLength;
    uint16_t USART_StopBits;
    uint16_t USART_Parity;
    uint16_t USART_Mode;
    uint16_t USART_HardwareFlowControl;
} USART_InitTypeDef;

void USART_Init(USART_TypeDef *usart, USART_InitTypeDef *init);
void USART_Cmd(USART_TypeDef *usart, FunctionalState state);
void USART_SendData(USART_TypeDef *usart, uint16_t data);
uint16_t USART_ReceiveData(USART_TypeDef *usart);
FlagStatus USART_GetFlagStatus(USART_TypeDef *usart, uint16_t flag);

#endif
