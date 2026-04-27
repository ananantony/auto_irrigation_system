/**
 * @file    bsp_usart1.c
 * @brief   USART1 薄封装：RX 中断 + 环形缓冲，TX 采用阻塞（批1）
 * @note    - HAL_UART_RxCpltCallback / HAL_UART_ErrorCallback 为 weak，本文件 override
 *          - huart1 由 Cube 在 usart.c 中定义
 */
#include "bsp_usart1.h"
#include "ring_buffer.h"
#include "app_config.h"
#include "stm32f1xx_hal.h"

extern UART_HandleTypeDef huart1;

static uint8_t          s_rx_ring_mem[BSP_USART1_RX_RING_SIZE];
static Util_RingBuffer  s_rx_ring;
static uint8_t          s_rx_byte;                 /* HAL 单字节接收 landing */
static uint16_t         s_rx_drop_cnt;             /* 环形满时的丢字节数 */
static uint16_t         s_rx_err_cnt;              /* ErrorCallback 累计 */

void Bsp_Usart1_InitPost(void)
{
    Util_RingBuffer_Init(&s_rx_ring, s_rx_ring_mem, (uint16_t)sizeof(s_rx_ring_mem));
    s_rx_drop_cnt = 0U;
    s_rx_err_cnt  = 0U;
    (void)HAL_UART_Receive_IT(&huart1, &s_rx_byte, 1U);
}

void Bsp_Usart1_SendBlock(const uint8_t *buf_p, uint16_t len)
{
    if ((buf_p == (const uint8_t *)0) || (len == 0U)) {
        return;
    }
    (void)HAL_UART_Transmit(&huart1, (uint8_t *)buf_p, len, 100U);
}

bool Bsp_Usart1_TryGetC(uint8_t *byte_p)
{
    return Util_RingBuffer_Get(&s_rx_ring, byte_p);
}

uint16_t Bsp_Usart1_RxUsed(void)
{
    return Util_RingBuffer_Used(&s_rx_ring);
}

uint16_t Bsp_Usart1_RxDropCnt(void)
{
    return s_rx_drop_cnt;
}

uint16_t Bsp_Usart1_RxErrCnt(void)
{
    return s_rx_err_cnt;
}

/* ------------- HAL weak 回调 override ------------- */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        if (!Util_RingBuffer_Put(&s_rx_ring, s_rx_byte)) {
            s_rx_drop_cnt++;
        }
        (void)HAL_UART_Receive_IT(&huart1, &s_rx_byte, 1U);
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        s_rx_err_cnt++;
        /* 清 ORE：读 SR 再读 DR；HAL 在 Error 处理中已部分清理，仍重启接收保守起见 */
        volatile uint32_t tmp;
        tmp = huart->Instance->SR;
        tmp = huart->Instance->DR;
        (void)tmp;
        (void)HAL_UART_Receive_IT(&huart1, &s_rx_byte, 1U);
    }
}
