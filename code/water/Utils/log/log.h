/**
 * @file    log.h
 * @brief   轻量日志：vsnprintf 到栈缓冲，通过 Bsp_Usart1_SendBlock 阻塞输出
 * @note    - 仅允许在主循上下文调用；禁止 ISR 调用
 *          - 批 1 阻塞 TX；后续批次可替换为 TX 环形+中断
 */
#ifndef LOG_H
#define LOG_H

#include <stdint.h>
#include <stdarg.h>

/**
 * @brief  初始化日志模块（本批无状态，仅占位）
 */
void Util_Log_Init(void);

/**
 * @brief  printf 风格输出（自动不追加换行，调用者自行在 fmt 里加 "\r\n"）
 * @return 实际发出的字节数
 */
int  Util_Log_Printf(const char *fmt_p, ...);

/**
 * @brief  原始字节输出（不做格式化）
 */
void Util_Log_RawWrite(const char *buf_p, uint16_t len);

#define LOG_INFO(fmt, ...)  Util_Log_Printf("[I] " fmt "\r\n", ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)  Util_Log_Printf("[W] " fmt "\r\n", ##__VA_ARGS__)
#define LOG_ERR(fmt, ...)   Util_Log_Printf("[E] " fmt "\r\n", ##__VA_ARGS__)

/**
 * @brief  同一调用点的限速日志：最小间隔 min_ms 才打一次
 */
#define LOG_RATELIMIT(min_ms, fmt, ...)                                             \
    do {                                                                            \
        static uint32_t s_last_ms = 0U;                                             \
        uint32_t now_ms = Bsp_Time_NowMs();                                         \
        if ((uint32_t)(now_ms - s_last_ms) >= (uint32_t)(min_ms)) {                 \
            s_last_ms = now_ms;                                                     \
            Util_Log_Printf(fmt "\r\n", ##__VA_ARGS__);                             \
        }                                                                           \
    } while (0)

#endif /* LOG_H */
