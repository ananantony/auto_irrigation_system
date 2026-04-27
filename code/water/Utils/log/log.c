/**
 * @file    log.c
 * @brief   日志实现：vsnprintf + 阻塞 TX（批1）
 */
#include "log.h"
#include "bsp_usart1.h"
#include "bsp_time.h"
#include "app_config.h"

#include <stdio.h>
#include <string.h>

void Util_Log_Init(void)
{
    /* 预留：后续批次若升级为 TX 环形+中断，此处初始化环形 */
}

int Util_Log_Printf(const char *fmt_p, ...)
{
    char    line[UTIL_LOG_LINE_MAX];
    va_list ap;
    int     n;

    va_start(ap, fmt_p);
    n = vsnprintf(line, sizeof(line), fmt_p, ap);
    va_end(ap);

    if (n <= 0) {
        return 0;
    }
    if ((uint32_t)n >= sizeof(line)) {
        n = (int)sizeof(line) - 1;
    }
    Bsp_Usart1_SendBlock((const uint8_t *)line, (uint16_t)n);
    return n;
}

void Util_Log_RawWrite(const char *buf_p, uint16_t len)
{
    if ((buf_p == (const char *)0) || (len == 0U)) {
        return;
    }
    Bsp_Usart1_SendBlock((const uint8_t *)buf_p, len);
}
