#include "app.h"
#include "app_config.h"
#include "board.h"

volatile uint32_t g_main_loop_count;
volatile uint8_t g_board_init_done;
volatile uint8_t g_app_init_done;

int main(void)
{
#if APP_BASIC_RUN_TEST
    g_board_init_done = 0xA5U;
    g_app_init_done = 0x5AU;
    while (1) {
        g_main_loop_count++;
    }
#else
    Board_Init();
    g_board_init_done = 1U;
    App_Init();
    g_app_init_done = 1U;
    while (1) {
        g_main_loop_count++;
        App_Task();
    }
#endif
}
