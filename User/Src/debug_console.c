#include "debug_console.h"
#include "board.h"
#include "stm32f10x_usart.h"
#include <stdarg.h>
#include <stdio.h>

void Debug_Init(void)
{
    Debug_Printf("\r\n\r\n[MOSS] STM32F103C8T6 SPL controller boot\r\n");
}

void Debug_Printf(const char *format, ...)
{
    char buffer[256];
    va_list args;
    int length;
    int i;
    uint32_t timeout;

    va_start(args, format);
    length = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    if (length < 0) return;
    if (length >= (int)sizeof(buffer)) length = sizeof(buffer) - 1;

    for (i = 0; i < length; i++) {
        timeout = 100000U;
        while (USART_GetFlagStatus(DEBUG_USART, USART_FLAG_TXE) == RESET && timeout-- > 0U) {}
        if (timeout == 0U) return;
        USART_SendData(DEBUG_USART, (uint8_t)buffer[i]);
    }
}

uint8_t Debug_ReadLine(char *buffer, uint16_t size)
{
    static uint16_t index;
    uint8_t ch;

    if (USART_GetFlagStatus(DEBUG_USART, USART_FLAG_RXNE) == RESET) return 0U;
    ch = (uint8_t)USART_ReceiveData(DEBUG_USART);

    if (ch == '\r' || ch == '\n') {
        if (index == 0U) return 0U;
        buffer[index] = '\0';
        index = 0U;
        Debug_Printf("\r\n");
        return 1U;
    }

    if (ch == 0x08U || ch == 0x7FU) {
        if (index > 0U) index--;
        return 0U;
    }

    if (index < size - 1U) {
        buffer[index++] = (char)ch;
        uint32_t timeout = 100000U;
        while (USART_GetFlagStatus(DEBUG_USART, USART_FLAG_TXE) == RESET && timeout-- > 0U) {}
        if (timeout > 0U) USART_SendData(DEBUG_USART, ch);
    }
    return 0U;
}
