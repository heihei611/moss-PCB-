#ifndef BOARD_H
#define BOARD_H

#include "stm32f10x.h"

#define BEEP_PORT               GPIOC
#define BEEP_PIN                GPIO_Pin_13
#define FAN_PORT                GPIOB
#define FAN_PIN                 GPIO_Pin_1
#define PUMP1_PORT              GPIOB
#define PUMP1_PIN               GPIO_Pin_4
#define PUMP2_PORT              GPIOB
#define PUMP2_PIN               GPIO_Pin_5
#define DHT11_PORT              GPIOB
#define DHT11_PIN               GPIO_Pin_14

#define LIGHT_ADC_CHANNEL       ADC_Channel_5
#define SOIL_ADC_CHANNEL        ADC_Channel_6

#define DEBUG_USART             USART3
#define DEBUG_USART_TX_PORT     GPIOB
#define DEBUG_USART_TX_PIN      GPIO_Pin_10
#define DEBUG_USART_RX_PORT     GPIOB
#define DEBUG_USART_RX_PIN      GPIO_Pin_11

void Board_Init(void);
void Board_AllOutputsOff(void);

#endif
