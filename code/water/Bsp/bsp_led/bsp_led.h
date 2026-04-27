/**
 * @file    bsp_led.h
 * @brief   板载心跳 LED（PC13）封装；屏蔽低电平亮的极性
 */
#ifndef BSP_LED_H
#define BSP_LED_H

#include <stdbool.h>

void Bsp_Led_Init(void);
void Bsp_Led_On(void);
void Bsp_Led_Off(void);
void Bsp_Led_Toggle(void);
bool Bsp_Led_IsOn(void);

#endif /* BSP_LED_H */
