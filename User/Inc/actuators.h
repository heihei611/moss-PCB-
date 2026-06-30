#ifndef ACTUATORS_H
#define ACTUATORS_H

#include <stdint.h>

void Actuators_Init(void);
void Actuators_SetPump1(uint8_t on);
void Actuators_SetPump2(uint8_t on);
void Actuators_SetFan(uint8_t on);
void Actuators_Beep(uint16_t duration_ms);
void Actuators_UpdateAutomatic(uint32_t now_ms);
void Actuators_UpdateBeep(uint32_t now_ms);
uint8_t Actuators_GetPump1(void);
uint8_t Actuators_GetPump2(void);
uint8_t Actuators_GetFan(void);

#endif
