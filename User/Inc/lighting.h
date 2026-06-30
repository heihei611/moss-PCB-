#ifndef LIGHTING_H
#define LIGHTING_H

#include <stdint.h>

enum {
    LIGHT_SCENE_NIGHT = 0U,
    LIGHT_SCENE_FIRST_GLOW,
    LIGHT_SCENE_SUNRISE,
    LIGHT_SCENE_MORNING,
    LIGHT_SCENE_DAYLIGHT,
    LIGHT_SCENE_GOLDEN_HOUR,
    LIGHT_SCENE_SUNSET,
    LIGHT_SCENE_AFTERGLOW
};

extern volatile uint16_t g_light_phase;
extern volatile uint8_t g_light_scene;
extern volatile uint8_t g_light_diag_step;

void Lighting_Set(uint8_t cold_percent, uint8_t warm_percent);
void Lighting_UpdateSunCycle(uint32_t now_ms, uint32_t cycle_ms);
void Lighting_UpdateNaturalSunCycle(uint32_t now_ms, uint32_t cycle_ms);
void Lighting_RunGpioDiagnostic(uint32_t now_ms);
uint8_t Lighting_GetCold(void);
uint8_t Lighting_GetWarm(void);

#endif
