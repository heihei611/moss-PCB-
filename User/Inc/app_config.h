#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/*
 * 1 UART heartbeat
 * 2 UART + sensors (default and safe)
 * 3 sensors + LCD
 * 4 dual-channel sunrise/sunset light demo
 * 5 relay sequence bench test
 * 6 integrated operation: sensors + LCD + UART + actuators + natural light
 * 7 slow natural sunrise/sunset atmosphere demo
 * 8 direct GPIO light-channel hardware diagnosis
 */
#ifndef APP_TEST_STAGE
#define APP_TEST_STAGE                 6U
#endif

/*
 * 1: CPU-only bring-up test. No board init, interrupts, peripherals or delays.
 * 0: Run the complete application selected by APP_TEST_STAGE.
 */
#define APP_BASIC_RUN_TEST             0U

/* 0: internal HSI/PLL 64 MHz; 1: external HSE/PLL 72 MHz. */
#ifndef CLOCK_USE_HSE
#define CLOCK_USE_HSE                  0U
#endif

#define UART_REPORT_INTERVAL_MS        1000UL
#define ADC_SAMPLE_INTERVAL_MS         500UL
#define DHT_SAMPLE_INTERVAL_MS         2000UL
#define LCD_REFRESH_INTERVAL_MS        500UL

#define SOIL_RAW_DRY                   3500U
#define SOIL_RAW_WET                   1300U
#define LIGHT_RAW_DARK                 3800U
#define LIGHT_RAW_BRIGHT               500U
 
#define PUMP1_INTERVAL_MS              600000UL
#define PUMP1_ON_MS                    3000UL
#define FAN_INTERVAL_MS                300000UL
#define FAN_ON_MS                      30000UL

#define LIGHT_DEMO_CYCLE_MS            120000UL
#define LIGHT_FULL_CYCLE_MS            86400000UL
#define LIGHT_FULL_START_HOUR          6UL
#define LIGHT_NATURAL_DEMO_CYCLE_MS    60000UL
#define LIGHT_NATURAL_START_PHASE      150UL
#define LIGHT_STAGE7_SELF_TEST_MS       8000UL

#define LCD_I2C_ADDRESS_7BIT           0x3FU
#define LCD_WIDTH                      128U
#define LCD_PAGES                      4U

#endif
