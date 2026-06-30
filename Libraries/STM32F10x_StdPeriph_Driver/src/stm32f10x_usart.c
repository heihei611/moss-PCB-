#include "stm32f10x_usart.h"
#include "stm32f10x_rcc.h"

void USART_Init(USART_TypeDef *usart, USART_InitTypeDef *init)
{
    RCC_ClocksTypeDef clocks;
    uint32_t pclk;

    RCC_GetClocksFreq(&clocks);
    pclk = (usart == USART1) ? clocks.PCLK2_Frequency : clocks.PCLK1_Frequency;

    usart->CR1 = 0U;
    usart->CR2 = init->USART_StopBits;
    usart->CR3 = init->USART_HardwareFlowControl;
    usart->BRR = (pclk + (init->USART_BaudRate / 2U)) / init->USART_BaudRate;
    usart->CR1 = init->USART_WordLength | init->USART_Parity | init->USART_Mode;
}

void USART_Cmd(USART_TypeDef *usart, FunctionalState state)
{
    if (state != DISABLE) usart->CR1 |= USART_CR1_UE;
    else usart->CR1 &= ~USART_CR1_UE;
}

void USART_SendData(USART_TypeDef *usart, uint16_t data) { usart->DR = data & 0x1FFU; }
uint16_t USART_ReceiveData(USART_TypeDef *usart) { return (uint16_t)(usart->DR & 0x1FFU); }

FlagStatus USART_GetFlagStatus(USART_TypeDef *usart, uint16_t flag)
{
    return ((usart->SR & flag) != 0U) ? SET : RESET;
}
