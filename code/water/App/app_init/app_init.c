/**
 * @file    app_init.c
 * @brief   应用层启动与主循节拍（批 1：心跳 + 启动日志）
 */
#include "app_init.h"

#include "app_config.h"
#include "app_version.h"

#include "bsp_time.h"
#include "bsp_led.h"
#include "bsp_usart1.h"
#include "bsp_reset_info.h"
#include "bsp_relay.h"
#include "bsp_tim2_pwm.h"

#include "log.h"
#include "heartbeat.h"
#include "cmd_parser.h"

/**
 * @brief  完成 CubeMX/裸 HAL 之后的应用层一次性初始化
 * @note   顺序: USART1 后处理 → 全继电器去励磁 → 泵 TIM2 PWM 并启动 → 串口命令解析器 → 日志
 *         → 读并清复位源 → LED → 心跳；随后打 boot 行与 "app ready"
 *         须在 `HAL_Init` + 时钟 + `MX_*_Init` 之后调用
 */
void App_Init(void)
{
    Bsp_Usart1_InitPost();
    Bsp_Relay_DeenergizeAll();
    Bsp_Tim2Pwm_PumpPwmStart();
    App_CmdParser_Init();
    Util_Log_Init();

    Bsp_ResetCause  cause;
    const char     *cause_name_p;
    Bsp_ResetInfo_ReadAndClear(&cause, &cause_name_p);

    Bsp_Led_Init();
    App_Heartbeat_Init();

    LOG_INFO("boot ver=%s build=%s %s rst=%s",
             APP_VER_STR, APP_BUILD_DATE, APP_BUILD_TIME, cause_name_p);
    LOG_INFO("app ready");
}

/**
 * @brief  应用主循环中每次迭代应调用的非阻塞服务例程
 * @note   当前: 轮询 USART 收包并处理命令、心跳灯与秒级健康日志；保持短小可尽快回到 while(1)
 */
void App_Loop(void)
{
    App_CmdParser_Tick();
    App_Heartbeat_Tick();
}
