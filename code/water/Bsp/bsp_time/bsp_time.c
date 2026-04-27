/**
 * @file    bsp_time.c
 * @brief   HAL_GetTick / HAL_Delay 的薄封装
 */
#include "bsp_time.h"
#include "stm32f1xx_hal.h"

uint32_t Bsp_Time_NowMs(void)
{
    return HAL_GetTick();
}

void Bsp_Time_DelayMs(uint32_t ms)
{
    HAL_Delay(ms);
}
