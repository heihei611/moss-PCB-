#ifndef DELAY_H
#define DELAY_H

#include <stdint.h>

extern volatile uint32_t g_tick_ms;

void Delay_Init(void);
void Delay_Tick(void);
void Delay_ms(uint32_t ms);
void Delay_us(uint16_t us);
uint32_t Millis(void);

#endif
