#include "lighting.h"
#include "board.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_tim.h"

static uint8_t cold;
static uint8_t warm;
volatile uint16_t g_light_phase;
volatile uint8_t g_light_scene;
volatile uint8_t g_light_diag_step;

static uint8_t ramp(uint32_t value, uint32_t start, uint32_t end, uint8_t from, uint8_t to)
{
    int32_t delta = (int32_t)to - (int32_t)from;
    if (end <= start || value <= start) return from;
    if (value >= end) return to;
    return (uint8_t)((int32_t)from + delta * (int32_t)(value - start) / (int32_t)(end - start));
}

static uint8_t smooth_ramp(uint32_t value, uint32_t start, uint32_t end,
                           uint8_t from, uint8_t to)
{
    uint32_t x;
    uint32_t eased;
    int32_t result;

    if (end <= start || value <= start) return from;
    if (value >= end) return to;

    x = (value - start) * 1000UL / (end - start);
    eased = x * x * (3000UL - 2UL * x) / 1000000UL;
    result = (int32_t)from + ((int32_t)to - (int32_t)from) * (int32_t)eased / 1000;
    return (uint8_t)result;
}

static uint16_t perceptual_pwm(uint8_t percent)
{
    uint32_t compare;
    if (percent == 0U) return 0U;
    if (percent >= 100U) return 999U;
    compare = (uint32_t)percent * percent * 999UL / 10000UL;
    if (compare == 0U) compare = 1U;
    return (uint16_t)compare;
}

static void set_natural_light(uint8_t cold_percent, uint8_t warm_percent)
{
    cold = cold_percent;
    warm = warm_percent;
    TIM_SetCompare1(TIM1, perceptual_pwm(cold_percent));
    TIM_SetCompare4(TIM1, perceptual_pwm(warm_percent));
}

void Lighting_Set(uint8_t cold_percent, uint8_t warm_percent)
{
    if (cold_percent > 100U) cold_percent = 100U;
    if (warm_percent > 100U) warm_percent = 100U;
    cold = cold_percent;
    warm = warm_percent;
    TIM_SetCompare1(TIM1, (uint16_t)((uint32_t)cold * 999UL / 100UL));
    TIM_SetCompare4(TIM1, (uint16_t)((uint32_t)warm * 999UL / 100UL));
}

void Lighting_UpdateSunCycle(uint32_t now_ms, uint32_t cycle_ms)
{
    uint32_t phase;
    uint8_t c = 0U;
    uint8_t w = 0U;
    if (cycle_ms == 0U) { Lighting_Set(0U, 0U); return; }
    phase = (now_ms % cycle_ms) * 1000UL / cycle_ms;

    if (phase < 200U) {
        c = 0U; w = 0U;
    } else if (phase < 300U) {
        w = ramp(phase, 200U, 260U, 0U, 80U);
        c = ramp(phase, 230U, 300U, 0U, 70U);
    } else if (phase < 700U) {
        c = ramp(phase, 300U, 420U, 70U, 100U);
        w = ramp(phase, 300U, 420U, 80U, 35U);
    } else if (phase < 800U) {
        c = ramp(phase, 700U, 800U, 100U, 0U);
        w = ramp(phase, 700U, 760U, 35U, 85U);
    } else if (phase < 880U) {
        w = ramp(phase, 800U, 880U, 85U, 0U);
    }
    Lighting_Set(c, w);
}

void Lighting_UpdateNaturalSunCycle(uint32_t now_ms, uint32_t cycle_ms)
{
    uint32_t phase;
    uint8_t c = 0U;
    uint8_t w = 0U;

    if (cycle_ms == 0U) {
        g_light_phase = 0U;
        g_light_scene = LIGHT_SCENE_NIGHT;
        set_natural_light(0U, 0U);
        return;
    }

    phase = (now_ms % cycle_ms) * 1000UL / cycle_ms;
    g_light_phase = (uint16_t)phase;

    if (phase < 80U || phase >= 950U) {
        g_light_scene = LIGHT_SCENE_NIGHT;
    } else if (phase < 180U) {
        g_light_scene = LIGHT_SCENE_FIRST_GLOW;
        w = smooth_ramp(phase, 80U, 180U, 0U, 12U);
    } else if (phase < 320U) {
        g_light_scene = LIGHT_SCENE_SUNRISE;
        w = smooth_ramp(phase, 180U, 320U, 12U, 88U);
        c = smooth_ramp(phase, 200U, 320U, 0U, 28U);
    } else if (phase < 450U) {
        g_light_scene = LIGHT_SCENE_MORNING;
        w = smooth_ramp(phase, 320U, 450U, 88U, 42U);
        c = smooth_ramp(phase, 320U, 450U, 28U, 88U);
    } else if (phase < 620U) {
        g_light_scene = LIGHT_SCENE_DAYLIGHT;
        w = smooth_ramp(phase, 450U, 620U, 42U, 30U);
        c = smooth_ramp(phase, 450U, 620U, 88U, 96U);
    } else if (phase < 730U) {
        g_light_scene = LIGHT_SCENE_GOLDEN_HOUR;
        w = smooth_ramp(phase, 620U, 730U, 30U, 52U);
        c = smooth_ramp(phase, 620U, 730U, 96U, 72U);
    } else if (phase < 850U) {
        g_light_scene = LIGHT_SCENE_SUNSET;
        w = smooth_ramp(phase, 730U, 850U, 52U, 95U);
        c = smooth_ramp(phase, 730U, 850U, 72U, 0U);
    } else {
        g_light_scene = LIGHT_SCENE_AFTERGLOW;
        w = smooth_ramp(phase, 850U, 950U, 95U, 0U);
    }

    set_natural_light(c, w);
}

void Lighting_RunGpioDiagnostic(uint32_t now_ms)
{
    GPIO_InitTypeDef gpio;
    (void)now_ms;

    TIM1->CCER = 0U;
    gpio.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_11;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOA, &gpio);

    /*
     * PA8/PA11 HIGH turns on Q1/Q2. The MOSFETs then pull CW-/WW- LOW.
     * CW-/WW- are not directly connected to STM32 GPIO pins.
     */
    GPIO_SetBits(GPIOA, GPIO_Pin_8 | GPIO_Pin_11);
    cold = 100U;
    warm = 100U;
    g_light_diag_step = 0xFFU;
}

uint8_t Lighting_GetCold(void) { return cold; }
uint8_t Lighting_GetWarm(void) { return warm; }
