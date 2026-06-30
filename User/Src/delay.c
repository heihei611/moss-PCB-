#include "delay.h"
#include "stm32f10x.h"

#define DELAY_LOOPS_PER_US  1U

volatile uint32_t g_tick_ms;

void Delay_Init(void)
{
    SysTick_Config(SystemCoreClock / 1000U);
}

void Delay_Tick(void)
{
    g_tick_ms++;
}

uint32_t Millis(void)
{
    return g_tick_ms;
}

void Delay_ms(uint32_t ms)
{
    while (ms-- > 0U) {
        Delay_us(1000U);
    }
}

void Delay_us(uint16_t us)
{
    volatile uint32_t loops = (uint32_t)us * DELAY_LOOPS_PER_US;
    while (loops-- > 0U) {
        __NOP();
    }
}
