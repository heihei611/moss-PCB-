#include "stm32f10x_i2c.h"
#include "stm32f10x_rcc.h"

void I2C_DeInit(I2C_TypeDef *i2c)
{
    if (i2c == I2C1) {
        RCC->APB1RSTR |= RCC_APB1RSTR_I2C1RST;
        RCC->APB1RSTR &= ~RCC_APB1RSTR_I2C1RST;
    }
}

void I2C_Init(I2C_TypeDef *i2c, I2C_InitTypeDef *init)
{
    RCC_ClocksTypeDef clocks;
    uint32_t pclk_mhz;
    uint32_t ccr;

    RCC_GetClocksFreq(&clocks);
    pclk_mhz = clocks.PCLK1_Frequency / 1000000U;
    ccr = clocks.PCLK1_Frequency / (init->I2C_ClockSpeed * 2U);
    if (ccr < 4U) ccr = 4U;

    i2c->CR1 &= ~I2C_CR1_PE;
    i2c->CR2 = pclk_mhz & I2C_CR2_FREQ;
    i2c->CCR = ccr;
    i2c->TRISE = pclk_mhz + 1U;
    i2c->OAR1 = init->I2C_AcknowledgedAddress | init->I2C_OwnAddress1;
    if (init->I2C_Ack != I2C_Ack_Disable) i2c->CR1 |= I2C_CR1_ACK;
}

void I2C_Cmd(I2C_TypeDef *i2c, FunctionalState state)
{
    if (state != DISABLE) i2c->CR1 |= I2C_CR1_PE;
    else i2c->CR1 &= ~I2C_CR1_PE;
}

void I2C_GenerateSTART(I2C_TypeDef *i2c, FunctionalState state)
{
    if (state != DISABLE) i2c->CR1 |= I2C_CR1_START;
}

void I2C_GenerateSTOP(I2C_TypeDef *i2c, FunctionalState state)
{
    if (state != DISABLE) i2c->CR1 |= I2C_CR1_STOP;
}

void I2C_Send7bitAddress(I2C_TypeDef *i2c, uint8_t address, uint8_t direction)
{
    i2c->DR = (uint8_t)((address & 0xFEU) | direction);
}

void I2C_SendData(I2C_TypeDef *i2c, uint8_t data) { i2c->DR = data; }

ErrorStatus I2C_CheckEvent(I2C_TypeDef *i2c, uint32_t event)
{
    volatile uint32_t dummy;
    switch (event) {
        case I2C_EVENT_MASTER_MODE_SELECT:
            return (i2c->SR1 & I2C_SR1_SB) ? SUCCESS : ERROR;
        case I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED:
            if ((i2c->SR1 & I2C_SR1_ADDR) != 0U) {
                dummy = i2c->SR1;
                dummy = i2c->SR2;
                (void)dummy;
                return SUCCESS;
            }
            return ERROR;
        case I2C_EVENT_MASTER_BYTE_TRANSMITTED:
            return ((i2c->SR1 & (I2C_SR1_TXE | I2C_SR1_BTF)) ==
                    (I2C_SR1_TXE | I2C_SR1_BTF)) ? SUCCESS : ERROR;
        default:
            return ERROR;
    }
}

FlagStatus I2C_GetFlagStatus(I2C_TypeDef *i2c, uint32_t flag)
{
    if (flag == I2C_FLAG_BUSY) return (i2c->SR2 & I2C_SR2_BUSY) ? SET : RESET;
    return (i2c->SR1 & flag) ? SET : RESET;
}

void I2C_ClearFlag(I2C_TypeDef *i2c, uint32_t flag) { i2c->SR1 &= ~flag; }
