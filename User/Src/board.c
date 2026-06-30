#include "board.h"
#include "delay.h"
#include "stm32f10x_conf.h"

static void gpio_init_all(void)
{
    GPIO_InitTypeDef gpio;

    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

    gpio.GPIO_Pin = BEEP_PIN;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(BEEP_PORT, &gpio);

    gpio.GPIO_Pin = FAN_PIN | PUMP1_PIN | PUMP2_PIN;
    GPIO_Init(GPIOB, &gpio);

    gpio.GPIO_Pin = DHT11_PIN;
    gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(DHT11_PORT, &gpio);

    gpio.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6;
    gpio.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &gpio);

    gpio.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_Init(GPIOB, &gpio);

    gpio.GPIO_Pin = DEBUG_USART_TX_PIN;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(DEBUG_USART_TX_PORT, &gpio);

    gpio.GPIO_Pin = DEBUG_USART_RX_PIN;
    gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(DEBUG_USART_RX_PORT, &gpio);

    gpio.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_11;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &gpio);
}

static void debug_usart_init(void)
{
    USART_InitTypeDef usart;
    usart.USART_BaudRate = 115200U;
    usart.USART_WordLength = USART_WordLength_8b;
    usart.USART_StopBits = USART_StopBits_1;
    usart.USART_Parity = USART_Parity_No;
    usart.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_Init(DEBUG_USART, &usart);
    USART_Cmd(DEBUG_USART, ENABLE);
}

static void adc1_init(void)
{
    ADC_InitTypeDef adc;
    uint32_t timeout;

    RCC_ADCCLKConfig(RCC_PCLK2_Div6);
    adc.ADC_Mode = ADC_Mode_Independent;
    adc.ADC_ScanConvMode = DISABLE;
    adc.ADC_ContinuousConvMode = DISABLE;
    adc.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    adc.ADC_DataAlign = ADC_DataAlign_Right;
    adc.ADC_NbrOfChannel = 1U;
    ADC_Init(ADC1, &adc);
    ADC_Cmd(ADC1, ENABLE);
    ADC_ResetCalibration(ADC1);
    timeout = 100000U;
    while (ADC_GetResetCalibrationStatus(ADC1) != RESET && timeout-- > 0U) {}
    ADC_StartCalibration(ADC1);
    timeout = 100000U;
    while (ADC_GetCalibrationStatus(ADC1) != RESET && timeout-- > 0U) {}
}

static void i2c1_init(void)
{
    I2C_InitTypeDef i2c;
    I2C_DeInit(I2C1);
    i2c.I2C_ClockSpeed = 100000U;
    i2c.I2C_Mode = I2C_Mode_I2C;
    i2c.I2C_DutyCycle = I2C_DutyCycle_2;
    i2c.I2C_OwnAddress1 = 0U;
    i2c.I2C_Ack = I2C_Ack_Disable;
    i2c.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_Init(I2C1, &i2c);
    I2C_Cmd(I2C1, ENABLE);
}

static void timers_init(void)
{
    RCC_ClocksTypeDef clocks;

    RCC_GetClocksFreq(&clocks);

    /* TIM1 CH1/CH4, 1 kHz PWM: PA8=cold white, PA11=warm white. */
    TIM1->CR1 = 0U;
    TIM1->PSC = (uint16_t)(clocks.PCLK2_Frequency / 1000000U - 1U);
    TIM1->ARR = 999U;
    TIM1->CCR1 = 0U;
    TIM1->CCR4 = 0U;
    TIM1->CCMR1 = (6U << 4) | TIM_CCMR1_OC1PE;
    TIM1->CCMR2 = (6U << 12) | TIM_CCMR2_OC4PE;
    TIM1->CCER = TIM_CCER_CC1E | TIM_CCER_CC4E;
    TIM1->BDTR = TIM_BDTR_MOE;
    TIM1->EGR = TIM_EGR_UG;
    TIM1->CR1 = TIM_CR1_ARPE | TIM_CR1_CEN;
}

void Board_AllOutputsOff(void)
{
    GPIO_ResetBits(BEEP_PORT, BEEP_PIN);
    GPIO_ResetBits(FAN_PORT, FAN_PIN);
    GPIO_ResetBits(PUMP1_PORT, PUMP1_PIN);
    GPIO_ResetBits(PUMP2_PORT, PUMP2_PIN);
    TIM_SetCompare1(TIM1, 0U);
    TIM_SetCompare4(TIM1, 0U);
}

void Board_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOA |
                          RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC |
                          RCC_APB2Periph_ADC1 | RCC_APB2Periph_TIM1, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1 | RCC_APB1Periph_USART3, ENABLE);

    gpio_init_all();
    Board_AllOutputsOff();
    debug_usart_init();
    adc1_init();
    i2c1_init();
    timers_init();
    Delay_Init();
}
