#include "lcd12832.h"
#include "app_config.h"
#include "delay.h"
#include "stm32f10x_i2c.h"
#include <ctype.h>
#include <string.h>

static uint8_t ready;

static const uint8_t digits[10][5] = {
    {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00},
    {0x42,0x61,0x51,0x49,0x46}, {0x21,0x41,0x45,0x4B,0x31},
    {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
    {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36}, {0x06,0x49,0x49,0x29,0x1E}
};

static const uint8_t uppercase[26][5] = {
    {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36},
    {0x3E,0x41,0x41,0x41,0x22}, {0x7F,0x41,0x41,0x22,0x1C},
    {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x09,0x01},
    {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F},
    {0x00,0x41,0x7F,0x41,0x00}, {0x20,0x40,0x41,0x3F,0x01},
    {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F},
    {0x3E,0x41,0x41,0x41,0x3E}, {0x7F,0x09,0x09,0x09,0x06},
    {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01},
    {0x3F,0x40,0x40,0x40,0x3F}, {0x1F,0x20,0x40,0x20,0x1F},
    {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,0x08,0x14,0x63},
    {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43}
};

static uint8_t wait_event(uint32_t event)
{
    uint32_t timeout = 100000U;
    while (I2C_CheckEvent(I2C1, event) == ERROR && timeout > 0U) {
        if (I2C_GetFlagStatus(I2C1, I2C_FLAG_AF) == SET) return 0U;
        timeout--;
    }
    return timeout > 0U;
}

static uint8_t start_address(void)
{
    uint32_t timeout = 100000U;
    while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY) == SET && timeout > 0U) timeout--;
    if (timeout == 0U) return 0U;

    I2C_GenerateSTART(I2C1, ENABLE);
    if (!wait_event(I2C_EVENT_MASTER_MODE_SELECT)) {
        I2C_GenerateSTOP(I2C1, ENABLE);
        return 0U;
    }
    I2C_Send7bitAddress(I2C1, (uint8_t)(LCD_I2C_ADDRESS_7BIT << 1), I2C_Direction_Transmitter);
    if (!wait_event(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED)) {
        I2C_ClearFlag(I2C1, I2C_FLAG_AF);
        I2C_GenerateSTOP(I2C1, ENABLE);
        return 0U;
    }
    return 1U;
}

static uint8_t write_control(uint8_t control, const uint8_t *data, uint16_t length)
{
    uint16_t i;
    if (!start_address()) { ready = 0U; return 0U; }
    I2C_SendData(I2C1, control);
    if (!wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED)) {
        I2C_GenerateSTOP(I2C1, ENABLE);
        ready = 0U;
        return 0U;
    }
    for (i = 0U; i < length; i++) {
        I2C_SendData(I2C1, data[i]);
        if (!wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED)) {
            I2C_GenerateSTOP(I2C1, ENABLE);
            ready = 0U;
            return 0U;
        }
    }
    I2C_GenerateSTOP(I2C1, ENABLE);
    return 1U;
}

static void command(uint8_t cmd) { write_control(0x00U, &cmd, 1U); }

static void set_page_column(uint8_t page, uint8_t column)
{
    command((uint8_t)(0xB0U + page));
    command((uint8_t)(0x10U + (column >> 4)));
    command((uint8_t)(column & 0x0FU));
}

static void glyph(char c, uint8_t out[6])
{
    const uint8_t *source = 0;
    uint8_t i;
    c = (char)toupper((unsigned char)c);
    if (c >= '0' && c <= '9') source = digits[c - '0'];
    else if (c >= 'A' && c <= 'Z') source = uppercase[c - 'A'];
    for (i = 0U; i < 6U; i++) out[i] = 0U;
    if (source != 0) {
        for (i = 0U; i < 5U; i++) out[i] = source[i];
        return;
    }
    switch (c) {
        case ':': out[1]=0x36; out[2]=0x36; break;
        case '%': out[0]=0x63; out[1]=0x13; out[2]=0x08; out[3]=0x64; out[4]=0x63; break;
        case '-': out[0]=0x08; out[1]=0x08; out[2]=0x08; out[3]=0x08; out[4]=0x08; break;
        case '.': out[2]=0x60; out[3]=0x60; break;
        case '/': out[0]=0x20; out[1]=0x10; out[2]=0x08; out[3]=0x04; out[4]=0x02; break;
        case '?': out[0]=0x02; out[1]=0x01; out[2]=0x51; out[3]=0x09; out[4]=0x06; break;
        default: break;
    }
}

uint8_t LCD12832_IsReady(void)
{
    ready = start_address();
    if (ready) I2C_GenerateSTOP(I2C1, ENABLE);
    return ready;
}

uint8_t LCD12832_Init(void)
{
    static const uint8_t init_commands[] = {
        0xE2,0xA3,0xA0,0xC8,0x22,0x81,0x30,0x2C,0x2E,
        0x2F,0xFF,0x72,0xFE,0xD6,0x90,0x9D,0xAF,0x40
    };
    uint8_t i;
    Delay_ms(20U);
    if (!LCD12832_IsReady()) return 0U;
    for (i = 0U; i < sizeof(init_commands); i++) {
        command(init_commands[i]);
        Delay_ms(1U);
    }
    LCD12832_Clear();
    return ready;
}

void LCD12832_Clear(void)
{
    uint8_t page;
    uint8_t block;
    uint8_t blank[16] = {0U};
    if (!ready) return;
    for (page = 0U; page < LCD_PAGES; page++) {
        set_page_column(page, 0U);
        for (block = 0U; block < 8U; block++) write_control(0x40U, blank, sizeof(blank));
    }
}

void LCD12832_PrintLine(uint8_t page, const char *text)
{
    uint8_t line[LCD_WIDTH] = {0U};
    uint8_t character[6];
    uint8_t column = 0U;
    if (!ready || page >= LCD_PAGES) return;
    while (*text != '\0' && column <= LCD_WIDTH - 6U) {
        glyph(*text++, character);
        memcpy(&line[column], character, 6U);
        column += 6U;
    }
    set_page_column(page, 0U);
    write_control(0x40U, line, sizeof(line));
}
