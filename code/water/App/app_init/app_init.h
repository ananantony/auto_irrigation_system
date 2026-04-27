/**
 * @file    app_init.h
 * @brief   应用层统一入口：供 main.c USER 区调用
 */
#ifndef APP_INIT_H
#define APP_INIT_H

/**
 * @brief  应用层初始化：日志 / UART RX 中断 / 复位来源 / 心跳
 * @note   必须在 HAL_Init + SystemClock_Config + MX_*_Init 之后调用
 */
void App_Init(void);

/**
 * @brief  应用层主循节拍：在 while(1) 中反复调用
 */
void App_Loop(void);

#endif /* APP_INIT_H */
