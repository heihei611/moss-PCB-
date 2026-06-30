#include "stm32f10x_gpio.h"

static uint32_t gpio_nibble(GPIO_InitTypeDef *init)
{
    switch (init->GPIO_Mode) {
        case GPIO_Mode_AIN:         return 0x0U;
        case GPIO_Mode_IN_FLOATING: return 0x4U;
        case GPIO_Mode_IPD:
        case GPIO_Mode_IPU:         return 0x8U;
        case GPIO_Mode_Out_PP:      return (uint32_t)init->GPIO_Speed;
        case GPIO_Mode_Out_OD:      return 0x4U | (uint32_t)init->GPIO_Speed;
        case GPIO_Mode_AF_PP:       return 0x8U | (uint32_t)init->GPIO_Speed;
        case GPIO_Mode_AF_OD:       return 0xCU | (uint32_t)init->GPIO_Speed;
        default:                    return 0x0U;
    }
}

void GPIO_Init(GPIO_TypeDef *port, GPIO_InitTypeDef *init)
{
    uint8_t pin;
    uint32_t nibble = gpio_nibble(init);
    volatile uint32_t *config;
    uint32_t shift;

    if (init->GPIO_Mode == GPIO_Mode_IPU) port->BSRR = init->GPIO_Pin;
    if (init->GPIO_Mode == GPIO_Mode_IPD) port->BRR = init->GPIO_Pin;

    for (pin = 0U; pin < 16U; pin++) {
        if ((init->GPIO_Pin & (1U << pin)) == 0U) continue;
        config = (pin < 8U) ? &port->CRL : &port->CRH;
        shift = ((uint32_t)pin & 7U) * 4U;
        *config = (*config & ~(0xFU << shift)) | (nibble << shift);
    }
}

void GPIO_SetBits(GPIO_TypeDef *port, uint16_t pins) { port->BSRR = pins; }
void GPIO_ResetBits(GPIO_TypeDef *port, uint16_t pins) { port->BRR = pins; }

void GPIO_WriteBit(GPIO_TypeDef *port, uint16_t pin, BitAction value)
{
    if (value != Bit_RESET) GPIO_SetBits(port, pin);
    else GPIO_ResetBits(port, pin);
}

BitAction GPIO_ReadInputDataBit(GPIO_TypeDef *port, uint16_t pin)
{
    return ((port->IDR & pin) != 0U) ? Bit_SET : Bit_RESET;
}

void GPIO_PinRemapConfig(uint32_t remap, FunctionalState state)
{
    (void)remap;
    if (state != DISABLE) {
        AFIO->MAPR = (AFIO->MAPR & ~(7U << 24)) | (2U << 24);
    }
}
