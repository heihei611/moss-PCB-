#ifndef DEBUG_CONSOLE_H
#define DEBUG_CONSOLE_H

#include <stdint.h>

void Debug_Init(void);
void Debug_Printf(const char *format, ...);
uint8_t Debug_ReadLine(char *buffer, uint16_t size);

#endif
