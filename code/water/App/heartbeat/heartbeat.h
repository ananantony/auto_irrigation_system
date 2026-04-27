/**
 * @file    heartbeat.h
 * @brief   心跳灯（PC13）节拍控制，并按 `APP_HEARTBEAT_LOG_PERIOD_MS` 经 USART1 打一行
 * @note    批 1：灯 1 Hz（翻转周期 500ms）
 *          批 2/3 将引入 IRR_FSM/SAFETY 状态，扩展为 1Hz / 3.3Hz / SOS 三节拍
 */
#ifndef HEARTBEAT_H
#define HEARTBEAT_H

void App_Heartbeat_Init(void);
void App_Heartbeat_Tick(void);

#endif /* HEARTBEAT_H */
