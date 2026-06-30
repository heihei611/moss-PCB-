#include "delay.h"

void SysTick_Handler(void)
{
    Delay_Tick();
}
