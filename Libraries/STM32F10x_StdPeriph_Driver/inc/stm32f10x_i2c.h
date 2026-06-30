#ifndef __STM32F10X_I2C_H
#define __STM32F10X_I2C_H

#include "stm32f10x.h"

#define I2C_Mode_I2C                    0x0000U
#define I2C_DutyCycle_2                 0x0000U
#define I2C_Ack_Disable                 0x0000U
#define I2C_AcknowledgedAddress_7bit    0x4000U
#define I2C_Direction_Transmitter       0x00U
#define I2C_EVENT_MASTER_MODE_SELECT               1U
#define I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED 2U
#define I2C_EVENT_MASTER_BYTE_TRANSMITTED          3U
#define I2C_FLAG_BUSY                    I2C_SR2_BUSY
#define I2C_FLAG_AF                      I2C_SR1_AF

typedef struct {
    uint32_t I2C_ClockSpeed;
    uint16_t I2C_Mode;
    uint16_t I2C_DutyCycle;
    uint16_t I2C_OwnAddress1;
    uint16_t I2C_Ack;
    uint16_t I2C_AcknowledgedAddress;
} I2C_InitTypeDef;

void I2C_DeInit(I2C_TypeDef *i2c);
void I2C_Init(I2C_TypeDef *i2c, I2C_InitTypeDef *init);
void I2C_Cmd(I2C_TypeDef *i2c, FunctionalState state);
void I2C_GenerateSTART(I2C_TypeDef *i2c, FunctionalState state);
void I2C_GenerateSTOP(I2C_TypeDef *i2c, FunctionalState state);
void I2C_Send7bitAddress(I2C_TypeDef *i2c, uint8_t address, uint8_t direction);
void I2C_SendData(I2C_TypeDef *i2c, uint8_t data);
ErrorStatus I2C_CheckEvent(I2C_TypeDef *i2c, uint32_t event);
FlagStatus I2C_GetFlagStatus(I2C_TypeDef *i2c, uint32_t flag);
void I2C_ClearFlag(I2C_TypeDef *i2c, uint32_t flag);

#endif
