/**
 * @file    bsp_led.c
 * @brief   PC13 心跳灯：极性为"低=亮、高=灭"，上电初值由 MX_GPIO_Init 拉高(灭)
 */
#include "bsp_led.h"
#include "main.h"
#include "stm32f1xx_hal.h"

void Bsp_Led_Init(void)
{
    /* GPIO 已由 MX_GPIO_Init 完成；此处确保初值为灭 */
    HAL_GPIO_WritePin(LED_HEARTBEAT_PC13_GPIO_Port, LED_HEARTBEAT_PC13_Pin, GPIO_PIN_SET);
}

void Bsp_Led_On(void)
{
    HAL_GPIO_WritePin(LED_HEARTBEAT_PC13_GPIO_Port, LED_HEARTBEAT_PC13_Pin, GPIO_PIN_RESET);
}

void Bsp_Led_Off(void)
{
    HAL_GPIO_WritePin(LED_HEARTBEAT_PC13_GPIO_Port, LED_HEARTBEAT_PC13_Pin, GPIO_PIN_SET);
}

void Bsp_Led_Toggle(void)
{
    HAL_GPIO_TogglePin(LED_HEARTBEAT_PC13_GPIO_Port, LED_HEARTBEAT_PC13_Pin);
}

bool Bsp_Led_IsOn(void)
{
    GPIO_PinState s = HAL_GPIO_ReadPin(LED_HEARTBEAT_PC13_GPIO_Port, LED_HEARTBEAT_PC13_Pin);
    return (s == GPIO_PIN_RESET);
}
