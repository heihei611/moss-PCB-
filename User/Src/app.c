#include "app.h"
#include "actuators.h"
#include "app_config.h"
#include "board.h"
#include "debug_console.h"
#include "delay.h"
#include "dht11.h"
#include "lcd12832.h"
#include "lighting.h"
#include "sensors.h"
#include "system_stm32f10x.h"
#include "stm32f10x_gpio.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    uint16_t soil_raw;
    uint16_t light_raw;
    uint8_t soil_percent;
    uint8_t light_percent;
    uint8_t temperature_c;
    uint8_t humidity_percent;
    uint8_t dht_valid;
} SensorData;

/*
 * Keep the latest sensor snapshot visible to the debugger from any context.
 * The external symbol and volatile qualifier make data.* reliable in Watch.
 */
volatile SensorData data;
#if APP_TEST_STAGE >= 2 && APP_TEST_STAGE != 7 && APP_TEST_STAGE != 8
static uint32_t last_adc_ms;
static uint32_t last_dht_ms;
#endif
static uint32_t last_report_ms;
#if APP_TEST_STAGE >= 3 && APP_TEST_STAGE != 7 && APP_TEST_STAGE != 8
static uint32_t last_lcd_ms;
#endif
static uint8_t lcd_ready;
static uint8_t light_auto;

static void print_help(void)
{
    Debug_Printf("Commands: status, help, beep, fan on/off, p1 on/off, p2 on/off,\r\n"
                 "          led <cold 0-100> <warm 0-100>, led off, led auto, lcd scan\r\n");
}

static void print_status(void)
{
    Debug_Printf("[DATA] T=%uC H=%u%% DHT=%s soil=%u(%u%%) light=%u(%u%%) "
                 "P1=%u P2=%u FAN=%u CW=%u%% WW=%u%%\r\n",
                 data.temperature_c, data.humidity_percent, data.dht_valid ? "OK" : "ERR",
                 data.soil_raw, data.soil_percent, data.light_raw, data.light_percent,
                 Actuators_GetPump1(), Actuators_GetPump2(), Actuators_GetFan(),
                 Lighting_GetCold(), Lighting_GetWarm());
}

static void handle_command(const char *command)
{
    unsigned int cold;
    unsigned int warm;
    if (strcmp(command, "help") == 0) print_help();
    else if (strcmp(command, "status") == 0) print_status();
    else if (strcmp(command, "beep") == 0) Actuators_Beep(150U);
    else if (strcmp(command, "fan on") == 0) Actuators_SetFan(1U);
    else if (strcmp(command, "fan off") == 0) Actuators_SetFan(0U);
    else if (strcmp(command, "p1 on") == 0) Actuators_SetPump1(1U);
    else if (strcmp(command, "p1 off") == 0) Actuators_SetPump1(0U);
    else if (strcmp(command, "p2 on") == 0) Actuators_SetPump2(1U);
    else if (strcmp(command, "p2 off") == 0) Actuators_SetPump2(0U);
    else if (strcmp(command, "led off") == 0) { light_auto = 0U; Lighting_Set(0U, 0U); }
    else if (strcmp(command, "led auto") == 0) light_auto = 1U;
    else if (sscanf(command, "led %u %u", &cold, &warm) == 2) {
        light_auto = 0U; Lighting_Set((uint8_t)cold, (uint8_t)warm);
    } else if (strcmp(command, "lcd scan") == 0) {
        Debug_Printf("[LCD] 0x%02X: %s\r\n", LCD_I2C_ADDRESS_7BIT,
                     LCD12832_IsReady() ? "ACK" : "NO ACK");
    } else Debug_Printf("[CMD] unknown: %s\r\n", command);
}

#if APP_TEST_STAGE >= 2 && APP_TEST_STAGE != 7 && APP_TEST_STAGE != 8
static void update_sensors(uint32_t now)
{
    DHT11_Data dht;
    if (now - last_adc_ms >= ADC_SAMPLE_INTERVAL_MS) {
        last_adc_ms = now;
        data.soil_raw = Sensors_ReadSoilRaw();
        data.light_raw = Sensors_ReadLightRaw();
        data.soil_percent = Sensors_RawToPercent(data.soil_raw, SOIL_RAW_DRY, SOIL_RAW_WET);
        data.light_percent = Sensors_RawToPercent(data.light_raw, LIGHT_RAW_DARK, LIGHT_RAW_BRIGHT);
    }
    if (now - last_dht_ms >= DHT_SAMPLE_INTERVAL_MS) {
        last_dht_ms = now;
        data.dht_valid = DHT11_Read(&dht);
        if (data.dht_valid) {
            data.humidity_percent = dht.humidity_integer;
            data.temperature_c = dht.temperature_integer;
        }
    }
}
#endif

#if APP_TEST_STAGE >= 3 && APP_TEST_STAGE != 7 && APP_TEST_STAGE != 8
static void update_lcd(uint32_t now)
{
    char line[24];
    if (!lcd_ready || now - last_lcd_ms < LCD_REFRESH_INTERVAL_MS) return;
    last_lcd_ms = now;
    snprintf(line, sizeof(line), "T:%uC H:%u%%", data.temperature_c, data.humidity_percent);
    LCD12832_PrintLine(0U, line);
    snprintf(line, sizeof(line), "SOIL:%u %u%%", data.soil_raw, data.soil_percent);
    LCD12832_PrintLine(1U, line);
    snprintf(line, sizeof(line), "LIGHT:%u %u%%", data.light_raw, data.light_percent);
    LCD12832_PrintLine(2U, line);
    snprintf(line, sizeof(line), "P1:%u P2:%u F:%u", Actuators_GetPump1(),
             Actuators_GetPump2(), Actuators_GetFan());
    LCD12832_PrintLine(3U, line);
}
#endif

#if APP_TEST_STAGE == 5
static void relay_bench_sequence(uint32_t now)
{
    static uint8_t last_step = 0xFFU;
    uint8_t step = (uint8_t)((now / 2000UL) % 4UL);
    if (step == last_step) return;
    last_step = step;
    Actuators_SetFan(step == 0U);
    Actuators_SetPump1(step == 1U);
    Actuators_SetPump2(step == 2U);
    if (step == 3U) Actuators_Beep(100U);
}
#endif

void App_Init(void)
{
    Debug_Init();
    Actuators_Init();
    Lighting_Set(0U, 0U);
    light_auto = (APP_TEST_STAGE == 4 || APP_TEST_STAGE == 6 || APP_TEST_STAGE == 7) ? 1U : 0U;
#if APP_TEST_STAGE >= 3 && APP_TEST_STAGE != 7 && APP_TEST_STAGE != 8
    lcd_ready = LCD12832_Init();
#endif
    Debug_Printf("[INIT] stage=%u clock=%luHz LCD=%s\r\n", APP_TEST_STAGE,
                 SystemCoreClock, lcd_ready ? "OK" : "SKIP/ERR");
    Debug_Printf("[PCB] PB10=USART3_TX, PB11=USART3_RX, PA5=LIGHT, PA6=SOIL, "
                 "PB14=DHT11, PA8=CW, PA11=WW, PB1=FAN, PB4=P1, PB5=P2\r\n");
    print_help();
}

void App_Task(void)
{
    static char command[64];
    uint32_t now = Millis();
    Actuators_UpdateBeep(now);
    if (Debug_ReadLine(command, sizeof(command))) handle_command(command);

#if APP_TEST_STAGE >= 2 && APP_TEST_STAGE != 7 && APP_TEST_STAGE != 8
    update_sensors(now);
#endif
#if APP_TEST_STAGE == 5
    relay_bench_sequence(now);
#elif APP_TEST_STAGE == 6
    /* Integrated demonstration: keep pump 1 and fan running continuously. */
    Actuators_SetPump1(1U);
    Actuators_SetFan(1U);
#elif APP_TEST_STAGE == 8
    Lighting_RunGpioDiagnostic(now);
#endif
    if (light_auto) {
#if APP_TEST_STAGE == 7
        if (now < 2000UL) {
            Lighting_Set(100U, 0U);
        } else if (now < 4000UL) {
            Lighting_Set(0U, 100U);
        } else if (now < 6000UL) {
            Lighting_Set(60U, 60U);
        } else if (now < LIGHT_STAGE7_SELF_TEST_MS) {
            Lighting_Set(0U, 0U);
        } else {
            Lighting_UpdateNaturalSunCycle(
                now - LIGHT_STAGE7_SELF_TEST_MS +
                (LIGHT_NATURAL_DEMO_CYCLE_MS * LIGHT_NATURAL_START_PHASE / 1000UL),
                LIGHT_NATURAL_DEMO_CYCLE_MS);
        }
#elif APP_TEST_STAGE == 6
        /*
         * Integrated presentation mode keeps every module running while the
         * complete natural-light cycle is compressed into one minute.
         */
        Lighting_UpdateNaturalSunCycle(now, LIGHT_NATURAL_DEMO_CYCLE_MS);
#else
        Lighting_UpdateSunCycle(now, LIGHT_DEMO_CYCLE_MS);
#endif
    }
#if APP_TEST_STAGE >= 3 && APP_TEST_STAGE != 7 && APP_TEST_STAGE != 8
    update_lcd(now);
#endif
    if (now - last_report_ms >= UART_REPORT_INTERVAL_MS) {
        last_report_ms = now;
#if APP_TEST_STAGE == 1
        Debug_Printf("[UART] heartbeat %lums\r\n", now);
#elif APP_TEST_STAGE == 7
        Debug_Printf("[LIGHT] phase=%u/1000 scene=%u CW=%u%% WW=%u%%\r\n",
                     g_light_phase, g_light_scene,
                     Lighting_GetCold(), Lighting_GetWarm());
#elif APP_TEST_STAGE == 8
        Debug_Printf("[LIGHT-DIAG] step=%u PA8=%u PA11=%u CW=%u%% WW=%u%%\r\n",
                     g_light_diag_step,
                     (GPIOA->ODR & GPIO_Pin_8) ? 1U : 0U,
                     (GPIOA->ODR & GPIO_Pin_11) ? 1U : 0U,
                     Lighting_GetCold(), Lighting_GetWarm());
#else
        print_status();
#endif
    }
}
