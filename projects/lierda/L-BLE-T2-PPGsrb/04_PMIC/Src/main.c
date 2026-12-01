/**
 *****************************************************************************************
 * @file main.c
 * @brief L-BLE-T2-PPGsrb 外部看门狗与 RGB 灯测试。
 *****************************************************************************************
 */

#include <stdbool.h>
#include <stdio.h>

#include "app_io.h"
#include "app_tim.h"
#include "board_SK.h"
#include "../../board_config.h"

/*
 * 临时旧硬件的两个指示灯接在 MSIO4/MSIO5。
 * 新板硬件到位后将该宏设为 0，即可关闭旧灯相关的初始化和闪烁逻辑。
 */
#ifndef WDG_ENABLE_LEGACY_LEDS
#define WDG_ENABLE_LEGACY_LEDS  1
#endif

#if WDG_ENABLE_LEGACY_LEDS
#define LEGACY_LED1_PIN         APP_IO_PIN_4
#define LEGACY_LED1_TYPE        APP_IO_TYPE_MSIO
#define LEGACY_LED2_PIN         APP_IO_PIN_5
#define LEGACY_LED2_TYPE        APP_IO_TYPE_MSIO
#endif

/* SGM706B 的典型超时时间为 1.6 秒，定时器每 250 ms 喂狗一次。 */
#define WDG_FEED_PERIOD_MS      250U
#define RGB_PHASE_PERIOD_MS     1000U
#define RGB_TICKS_PER_PHASE     (RGB_PHASE_PERIOD_MS / WDG_FEED_PERIOD_MS)

static app_tim_params_t s_wdg_timer;
static app_io_pin_state_t s_wdi_level = APP_IO_PIN_RESET;
static volatile uint32_t s_rgb_tick_count;
static volatile bool s_rgb_update_pending;

static bool io_output_init(app_io_type_t type, uint32_t pin, app_io_pin_state_t initial_level)
{
    app_io_init_t io_init = APP_IO_DEFAULT_CONFIG;

    io_init.pull = APP_IO_NOPULL;
    io_init.mode = APP_IO_MODE_OUTPUT;
    io_init.pin = pin;
    io_init.mux = APP_IO_MUX;

    if (app_io_init(type, &io_init) != APP_DRV_SUCCESS)
    {
        return false;
    }

    app_io_write_pin(type, pin, initial_level);
    return true;
}

/* 将 GPIO14 配置为 SGM706B 的 WDI 喂狗输出。 */
static bool wdg_init(void)
{
    s_wdi_level = APP_IO_PIN_RESET;
    return io_output_init(WDI_TYPE, WDI_PIN, s_wdi_level);
}

/* WDI 每发生一次电平翻转，SGM706B 的看门狗计数器便重新计时。 */
static void wdg_feed(void)
{
    s_wdi_level = (s_wdi_level == APP_IO_PIN_RESET) ? APP_IO_PIN_SET : APP_IO_PIN_RESET;
    app_io_write_pin(WDI_TYPE, WDI_PIN, s_wdi_level);
}

/* 通用定时器中断：喂狗，并产生每秒一次的 RGB 更新请求。 */
static void wdg_timer_event_handler(app_tim_evt_t *p_evt)
{
    if (*p_evt != APP_TIM_EVT_DONE)
    {
        return;
    }

    wdg_feed();

    s_rgb_tick_count++;
    if (s_rgb_tick_count >= RGB_TICKS_PER_PHASE)
    {
        s_rgb_tick_count = 0U;
        s_rgb_update_pending = true;
    }
}

/* 使用通用定时器 0，每 250 ms 产生一次更新中断。 */
static bool wdg_timer_init(void)
{
    s_wdg_timer.id = APP_TIM_ID_0;
    s_wdg_timer.init.auto_reload = (SystemCoreClock / 1000U * WDG_FEED_PERIOD_MS) - 1U;

    if (app_tim_init(&s_wdg_timer, wdg_timer_event_handler) != APP_DRV_SUCCESS)
    {
        return false;
    }

    return app_tim_start(APP_TIM_ID_0) == APP_DRV_SUCCESS;
}

static bool rgb_led_init(void)
{
    const app_io_pin_state_t off_level = (LED_ACTIVE_LEVEL == APP_IO_PIN_RESET) ?
                                         APP_IO_PIN_SET : APP_IO_PIN_RESET;

    return io_output_init(LED_RED_TYPE, LED_RED_PIN, off_level)
        && io_output_init(LED_GREEN_TYPE, LED_GREEN_PIN, off_level)
        && io_output_init(LED_BLUE_TYPE, LED_BLUE_PIN, off_level);
}

static void rgb_led_off(void)
{
    const app_io_pin_state_t off_level = (LED_ACTIVE_LEVEL == APP_IO_PIN_RESET) ?
                                         APP_IO_PIN_SET : APP_IO_PIN_RESET;

    app_io_write_pin(LED_RED_TYPE, LED_RED_PIN, off_level);
    app_io_write_pin(LED_GREEN_TYPE, LED_GREEN_PIN, off_level);
    app_io_write_pin(LED_BLUE_TYPE, LED_BLUE_PIN, off_level);
}

static void rgb_led_set(app_io_type_t type, uint32_t pin)
{
    rgb_led_off();
    app_io_write_pin(type, pin, LED_ACTIVE_LEVEL);
}

/* 每调用一次切换到下一个颜色：红 -> 绿 -> 蓝。 */
static void rgb_led_cycle(void)
{
    static uint8_t color_index;

    switch (color_index)
    {
        case 0U:
            rgb_led_set(LED_RED_TYPE, LED_RED_PIN);
            break;

        case 1U:
            rgb_led_set(LED_GREEN_TYPE, LED_GREEN_PIN);
            break;

        default:
            rgb_led_set(LED_BLUE_TYPE, LED_BLUE_PIN);
            break;
    }

    color_index = (color_index + 1U) % 3U;
}

#if WDG_ENABLE_LEGACY_LEDS
static bool legacy_led_init(void)
{
    return io_output_init(LEGACY_LED1_TYPE, LEGACY_LED1_PIN, APP_IO_PIN_RESET)
        && io_output_init(LEGACY_LED2_TYPE, LEGACY_LED2_PIN, APP_IO_PIN_RESET);
}

/* 旧板两个 LED 同步闪烁，亮灭状态每秒切换一次。 */
static void legacy_led_toggle(void)
{
    static bool led_is_on;
    const app_io_pin_state_t level = led_is_on ? APP_IO_PIN_RESET : APP_IO_PIN_SET;

    app_io_write_pin(LEGACY_LED1_TYPE, LEGACY_LED1_PIN, level);
    app_io_write_pin(LEGACY_LED2_TYPE, LEGACY_LED2_PIN, level);
    led_is_on = !led_is_on;
}
#endif

int main(void)
{
    board_init();
    printf("\r\nL-BLE-T2-PPGsrb 外部看门狗与 RGB 灯测试\r\n");

    if (!wdg_init() || !rgb_led_init())
    {
        printf("WDI 或 RGB 灯初始化失败。\r\n");
        while (1) { }
    }

#if WDG_ENABLE_LEGACY_LEDS
    if (!legacy_led_init())
    {
        printf("旧板 LED（MSIO4/MSIO5）初始化失败。\r\n");
        while (1) { }
    }
#endif

    /* 启动定时器前先产生第一个 WDI 边沿。 */
    wdg_feed();
    if (!wdg_timer_init())
    {
        printf("看门狗定时器初始化失败。\r\n");
        while (1) { }
    }

    rgb_led_cycle();
#if WDG_ENABLE_LEGACY_LEDS
    legacy_led_toggle();
#endif
    printf("通用定时器每 %u ms 喂狗，RGB 每 %u ms 切换。\r\n",
           WDG_FEED_PERIOD_MS, RGB_PHASE_PERIOD_MS);

    while (1)
    {
        if (s_rgb_update_pending)
        {
            s_rgb_update_pending = false;
            rgb_led_cycle();
#if WDG_ENABLE_LEGACY_LEDS
            legacy_led_toggle();
#endif
        }

        __WFI();
    }
}
