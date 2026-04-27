/**
 * @file    bsp_reset_info.h
 * @brief   复位来源识别：读 RCC->CSR 标志并清 RMVF
 * @note    仅在上电启动流程早期调用一次；之后读到的值会因 RMVF 清除而为 UNKNOWN
 */
#ifndef BSP_RESET_INFO_H
#define BSP_RESET_INFO_H

#include <stdint.h>

typedef enum {
    BSP_RESET_CAUSE_UNKNOWN = 0,
    BSP_RESET_CAUSE_POR_PDR = 1,   /* 上电 / 掉电 (PORRSTF/PWRRSTF) */
    BSP_RESET_CAUSE_PIN     = 2,   /* 外部 NRST 引脚 (PINRSTF) */
    BSP_RESET_CAUSE_SOFT    = 3,   /* 软件复位 (SFTRSTF) */
    BSP_RESET_CAUSE_IWDG    = 4,   /* 独立看门狗 (IWDGRSTF) */
    BSP_RESET_CAUSE_WWDG    = 5,   /* 窗口看门狗 (WWDGRSTF) */
    BSP_RESET_CAUSE_LOW_PWR = 6    /* 低功耗 (LPWRRSTF) */
} Bsp_ResetCause;

/**
 * @brief  读取并返回最近一次复位来源，同时清 RMVF
 * @param  cause_p  输出的枚举
 * @param  name_pp  输出的短名指针（"POR"/"PIN"/"SOFT"/"IWDG"/"WWDG"/"LPWR"/"???"）
 */
void Bsp_ResetInfo_ReadAndClear(Bsp_ResetCause *cause_p, const char **name_pp);

#endif /* BSP_RESET_INFO_H */
