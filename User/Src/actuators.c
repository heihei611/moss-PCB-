#include "actuators.h"
#include "app_config.h"
#include "board.h"
#include "delay.h"
#include "stm32f10x_gpio.h"

static uint8_t pump1_on;
static uint8_t pump2_on;
static uint8_t fan_on;
static uint32_t pump1_changed_ms;
static uint32_t fan_changed_ms;
static uint32_t beep_off_ms;

static void write_output(GPIO_TypeDef *port, uint16_t pin, uint8_t on)
{
    GPIO_WriteBit(port, pin, on ? Bit_SET : Bit_RESET);
}

void Actuators_Init(void)
{
    Actuators_SetPump1(0U);
    Actuators_SetPump2(0U);
    Actuators_SetFan(0U);
    GPIO_ResetBits(BEEP_PORT, BEEP_PIN);
    pump1_changed_ms = Millis();
    fan_changed_ms = Millis();
}

void Actuators_SetPump1(uint8_t on) { pump1_on = on ? 1U : 0U; write_output(PUMP1_PORT, PUMP1_PIN, pump1_on); }
void Actuators_SetPump2(uint8_t on) { pump2_on = on ? 1U : 0U; write_output(PUMP2_PORT, PUMP2_PIN, pump2_on); }
void Actuators_SetFan(uint8_t on) { fan_on = on ? 1U : 0U; write_output(FAN_PORT, FAN_PIN, fan_on); }

void Actuators_Beep(uint16_t duration_ms)
{
    GPIO_SetBits(BEEP_PORT, BEEP_PIN);
    beep_off_ms = Millis() + duration_ms;
}

void Actuators_UpdateBeep(uint32_t now_ms)
{
    if (beep_off_ms != 0U && (int32_t)(now_ms - beep_off_ms) >= 0) {
        GPIO_ResetBits(BEEP_PORT, BEEP_PIN);
        beep_off_ms = 0U;
    }
}

void Actuators_UpdateAutomatic(uint32_t now_ms)
{
    if (!pump1_on && now_ms - pump1_changed_ms >= PUMP1_INTERVAL_MS) {
        Actuators_SetPump1(1U); pump1_changed_ms = now_ms;
    } else if (pump1_on && now_ms - pump1_changed_ms >= PUMP1_ON_MS) {
        Actuators_SetPump1(0U); pump1_changed_ms = now_ms;
    }

    if (!fan_on && now_ms - fan_changed_ms >= FAN_INTERVAL_MS) {
        Actuators_SetFan(1U); fan_changed_ms = now_ms;
    } else if (fan_on && now_ms - fan_changed_ms >= FAN_ON_MS) {
        Actuators_SetFan(0U); fan_changed_ms = now_ms;
    }
}

uint8_t Actuators_GetPump1(void) { return pump1_on; }
uint8_t Actuators_GetPump2(void) { return pump2_on; }
uint8_t Actuators_GetFan(void) { return fan_on; }
