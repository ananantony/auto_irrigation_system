/**
 * @file    bsp_relay.h
 * @brief   泵、四路区阀继电器（**低电平吸合**），与 `main.h` 管脚名一致
 * @note    0～3 对应 Z1～Z4；**仅** Bsp 写 GPIO，命令层经本头公开 API
 */
#ifndef BSP_RELAY_H
#define BSP_RELAY_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief  上电后**再**保一次：泵释放、四阀**全部**释放（高=关），与基线初值一致
 */
void     Bsp_Relay_DeenergizeAll(void);

/**
 * @brief  泵继电器：true=**吸合**（低电平，泵侧得电/允许泵）
 */
void     Bsp_Relay_PumpSetEnergize(bool is_on);

/**
 * @brief  某区阀；true=吸合（开阀）
 * @param  idx  0～3 → Z1～Z4
 */
void     Bsp_Relay_ValveSet(uint8_t idx, bool is_energize);

/**
 * @brief  仅**一路**开阀，其余阀**全关**（同刻一阀，专篇策略）
 * @param  idx 0～3
 */
void     Bsp_Relay_ValveOpenSingle(uint8_t idx);

/**
 * @brief  四路阀**全关**（不碰泵）
 */
void     Bsp_Relay_AllValvesOff(void);

/**
 * @brief  关**单路**阀，其余**不变**
 */
void     Bsp_Relay_ValveOff(uint8_t idx);

/**
 * @brief  泵路是否**吸合**（低）
 */
bool     Bsp_Relay_PumpGetEnergized(void);

/**
 * @brief  阀 idx 是否吸合
 */
bool     Bsp_Relay_ValveGetEnergized(uint8_t idx);

#endif /* BSP_RELAY_H */
