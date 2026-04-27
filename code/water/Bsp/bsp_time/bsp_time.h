/**
 * @file    bsp_time.h
 * @brief   系统时基薄封装：屏蔽 HAL_GetTick，供 Utils/App 层调用
 * @note    返回值为 1 ms 粒度的系统运行时间；32 位约 49.7 天回绕。
 */
#ifndef BSP_TIME_H
#define BSP_TIME_H

#include <stdint.h>

/**
 * @brief  返回自启动以来的毫秒数
 */
uint32_t Bsp_Time_NowMs(void);

/**
 * @brief  简易毫秒级阻塞延时（仅用于初始化阶段）
 */
void     Bsp_Time_DelayMs(uint32_t ms);

#endif /* BSP_TIME_H */
