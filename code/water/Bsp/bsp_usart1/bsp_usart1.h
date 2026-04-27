/**
 * @file    bsp_usart1.h
 * @brief   USART1（PA9/PA10）封装：RX 中断入环形；TX 阻塞（批1）
 * @note    Cube 已完成 GPIO/NVIC/波特率配置；本模块只负责
 *          - 开启 HAL_UART_Receive_IT 并实现 RxCpltCallback / ErrorCallback
 *          - 暴露环形 RX 读接口 / TX 阻塞发送 / 观测计数器
 */
#ifndef BSP_USART1_H
#define BSP_USART1_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief  在 HAL_UART_Init 之后调用；开启 RX 1-byte 中断接收
 */
void     Bsp_Usart1_InitPost(void);

/**
 * @brief  阻塞发送一段字节
 * @note   批1 实现：直接 HAL_UART_Transmit，timeout=100ms；主循上下文使用
 */
void     Bsp_Usart1_SendBlock(const uint8_t *buf_p, uint16_t len);

/**
 * @brief  尝试从 RX 环形取 1 字节（非阻塞）
 * @retval true=取到；false=空
 */
bool     Bsp_Usart1_TryGetC(uint8_t *byte_p);

/**
 * @brief  RX 环形已占用字节数
 */
uint16_t Bsp_Usart1_RxUsed(void);

/**
 * @brief  RX 环形满导致的丢弃累计计数（非清零计数）
 */
uint16_t Bsp_Usart1_RxDropCnt(void);

/**
 * @brief  UART 错误回调累计计数（ORE/NE/FE 等）
 */
uint16_t Bsp_Usart1_RxErrCnt(void);

#endif /* BSP_USART1_H */
