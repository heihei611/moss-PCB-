#ifndef LCD12832_H
#define LCD12832_H

#include <stdint.h>

uint8_t LCD12832_Init(void);
void LCD12832_Clear(void);
void LCD12832_PrintLine(uint8_t page, const char *text);
uint8_t LCD12832_IsReady(void);

#endif
