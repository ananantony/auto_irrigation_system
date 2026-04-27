/**
 * @file    bsp_reset_info.c
 * @brief   RCC->CSR 复位标志读取与清除
 */
#include "bsp_reset_info.h"
#include "stm32f1xx_hal.h"

void Bsp_ResetInfo_ReadAndClear(Bsp_ResetCause *cause_p, const char **name_pp)
{
    Bsp_ResetCause cause = BSP_RESET_CAUSE_UNKNOWN;
    const char    *name  = "???";

    /* 判定顺序：先判看门狗/软件/外部按钮，最后 POR；匹配到即跳出 */
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST) != RESET) {
        cause = BSP_RESET_CAUSE_LOW_PWR; name = "LPWR";
    } else if (__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST) != RESET) {
        cause = BSP_RESET_CAUSE_WWDG;    name = "WWDG";
    } else if (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET) {
        cause = BSP_RESET_CAUSE_IWDG;    name = "IWDG";
    } else if (__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST) != RESET) {
        cause = BSP_RESET_CAUSE_SOFT;    name = "SOFT";
    } else if (__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST) != RESET) {
        cause = BSP_RESET_CAUSE_POR_PDR; name = "POR";
    } else if (__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST) != RESET) {
        cause = BSP_RESET_CAUSE_PIN;     name = "PIN";
    }

    __HAL_RCC_CLEAR_RESET_FLAGS();

    if (cause_p != (Bsp_ResetCause *)0) {
        *cause_p = cause;
    }
    if (name_pp != (const char **)0) {
        *name_pp = name;
    }
}
