/**
 * @file    bsp_tim2_pwm.c
 * @brief   TIM2_CH1 泵 PWM：HAL 唯一占空出口
 */
#include "bsp_tim2_pwm.h"

#include "tim.h"
#include "stm32f1xx_hal.h"

#include "app_config.h"

extern TIM_HandleTypeDef htim2;

static uint16_t s_last_permille;

static void Bsp_Tim2Pwm_CcrFromPermille(uint16_t permille, uint32_t *ccr_p)
{
    uint32_t full;
    uint32_t ccr;

    if (permille > 1000U) {
        permille = 1000U;
    }
    full = (uint32_t)htim2.Instance->ARR + 1U;
    ccr  = ((uint32_t)permille * full) / 1000U;
    if (ccr > full) {
        ccr = full;
    }
    *ccr_p = ccr;
}

void Bsp_Tim2Pwm_PumpPwmStart(void)
{
    s_last_permille = 0U;
    (void)HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0U);
}

void Bsp_Tim2Pwm_PumpPermilleSet(uint16_t permille)
{
    uint32_t ccr;
    uint16_t p = permille;

    if (p > CFG_D_MAX_ABS_PERMILLE) {
        p = (uint16_t)CFG_D_MAX_ABS_PERMILLE;
    }
    Bsp_Tim2Pwm_CcrFromPermille(p, &ccr);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, ccr);
    s_last_permille = p;
}

uint16_t Bsp_Tim2Pwm_PumpPermilleGet(void)
{
    return s_last_permille;
}
