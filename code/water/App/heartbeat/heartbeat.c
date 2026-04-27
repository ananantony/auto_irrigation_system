/**
 * @file    heartbeat.c
 * @brief   心跳灯节拍 + 串口每秒一行（`APP_HEARTBEAT_LOG_PERIOD_MS`）
 */
#include "heartbeat.h"
#include "bsp_led.h"
#include "bsp_time.h"
#include "app_config.h"
#include "log.h"

static uint32_t s_last_toggle_ms;
static uint32_t s_last_hb_log_ms;

/**
 * @brief  心跳模块状态初始化
 * @note   关 LED 并用当前时间戳初值化切灯、串口打 hb 的单调时钟基准
 */
void App_Heartbeat_Init(void)
{
    Bsp_Led_Off();
    s_last_toggle_ms = Bsp_Time_NowMs();
    s_last_hb_log_ms = s_last_toggle_ms;
}

/**
 * @brief  按 `APP_HEARTBEAT_NORMAL_MS` 翻转板载灯，并按 `APP_HEARTBEAT_LOG_PERIOD_MS` 打一行运行时间
 * @note   用 `Bsp_Time_NowMs` 作差，主循环中周期性调用；无阻塞
 */
void App_Heartbeat_Tick(void)
{
    uint32_t now_ms = Bsp_Time_NowMs();
    if ((uint32_t)(now_ms - s_last_toggle_ms) >= APP_HEARTBEAT_NORMAL_MS) {
        s_last_toggle_ms = now_ms;
        Bsp_Led_Toggle();
    }
    if ((uint32_t)(now_ms - s_last_hb_log_ms) >= APP_HEARTBEAT_LOG_PERIOD_MS) {
        s_last_hb_log_ms = now_ms;
        LOG_INFO("hb uptime_ms=%lu", (unsigned long)now_ms);
    }
}
