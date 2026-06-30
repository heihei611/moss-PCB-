#include "stm32f10x.h"
#include "system_stm32f10x.h"

uint32_t SystemCoreClock = 8000000U;

void SystemInit(void)
{
    /* Reset default: internal HSI 8 MHz, no PLL and no clock-ready wait loop. */
    RCC->CR |= RCC_CR_HSION;
    RCC->CFGR = 0U;
    RCC->CR &= ~(RCC_CR_HSEON | RCC_CR_CSSON | RCC_CR_PLLON);
    RCC->CIR = 0U;
    FLASH->ACR = 0U;
    SystemCoreClock = 8000000U;
    SCB->VTOR = FLASH_BASE;
}

void SystemCoreClockUpdate(void)
{
    SystemCoreClock = 8000000U;
}
