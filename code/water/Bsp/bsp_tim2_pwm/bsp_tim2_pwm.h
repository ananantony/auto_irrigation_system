/**
 * @file    bsp_tim2_pwm.h
 * @brief   TIM2 CH1 泵 PWM 封装（千分比 CCR，唯一占空经此模块）
 * @note    `htim2` 由 `tim.c` / Cube 定义，本层 `extern` 后仅作 `Bsp_` 封装
 */
#ifndef BSP_TIM2_PWM_H
#define BSP_TIM2_PWM_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief  在 `MX_TIM2_Init` 之后调用：启动 CH1 PWM 通道（初值 0%）
 */
void     Bsp_Tim2Pwm_PumpPwmStart(void);

/**
 * @brief  设置泵占空，千分比 0～1000
 * @note   与专篇 V2.0 一致，内部用 `(permille * (ARR+1)) / 1000` 入 CCR
 */
void     Bsp_Tim2Pwm_PumpPermilleSet(uint16_t permille);

/**
 * @brief  上次写入的千分比（调试用、status 输出）
 */
uint16_t Bsp_Tim2Pwm_PumpPermilleGet(void);

#endif /* BSP_TIM2_PWM_H */
