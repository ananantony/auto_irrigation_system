/**
 * @file    cmd_parser.c
 * @brief   从 `Bsp_Usart1` 取字节拼行，表驱动命令（V2.0）
 */
#include "cmd_parser.h"

#include "app_config.h"
#include "app_version.h"
#include "bsp_relay.h"
#include "bsp_time.h"
#include "bsp_tim2_pwm.h"
#include "bsp_usart1.h"
#include "log.h"

#include <stdio.h>
#include <string.h>

static char     s_line_buf[APP_CMDPARSER_LINE_MAX];
static uint16_t s_line_len;
static bool     s_skip_to_nl;
static uint32_t s_cmd_err_long_cnt;
static uint32_t s_line_last_rx_ms;

/**
 * @brief  将字符串中 ASCII 大写字母 (A–Z) 转成小写 (a–z)
 * @param  p  以 '\\0' 结尾的可写缓冲区首指针
 * @note   只处理大写，其余字节原样；用于命令子串与 strcmp 的固定小写表匹配
 */
static void App_Cmd_ToLowerInPlace(char *p)
{
    while (*p != (char)0) {
        if (*p >= 'A' && *p <= 'Z') {
            *p = (char)(*p + 0x20);
        }
        p++;
    }
}

/**
 * @brief  去除命令行头尾的空白 (空格/制表符) 及行尾回车/换行
 * @param  p  以 '\\0' 结尾的可写缓冲区，结果仍写回同一缓冲区
 * @note   先 memmove 左端非空白到起点，再从末尾向前擦除 '\t' '\r' '\n' 等
 */
static void App_Cmd_TrimInPlace(char *p)
{
    char *end;
    char *s = p;
    size_t  len;
    char *w;

    while ((unsigned char)*s == (unsigned char)' ' || (unsigned char)*s == (unsigned char)'\t') {
        s++;
    }
    if (s != p) {
        memmove(p, s, strlen(s) + 1U);
    }
    len = strlen(p);
    if (len == 0U) {
        return;
    }
    end = p + len;
    w   = end;
    while (w > p) {
        w--;
        if (*w == ' ' || *w == '\t' || (unsigned char)*w == (unsigned char)'\r' ||
            (unsigned char)*w == (unsigned char)'\n') {
            *w = (char)0;
        } else {
            break;
        }
    }
}

/**
 * @brief  解析并执行一行串口命令（V2.0 文本子集）
 * @param  line_p  一行以 '\\0' 结尾的文本；内部会拷贝、trim、转小写再分支
 * @note   支持: help|?、ver、status、run|stop(占位未实现)、pump off|pump 0-100、
 *         valve open 0-3(互斥开一路)、valve close|valve close 0-3；
 *         泵: 百分数×10 为千分比，非零时吸合泵继电器
 */
static void App_Cmd_HandleLine(const char *line_p)
{
    char        local[APP_CMDPARSER_LINE_MAX];
    int         n;
    unsigned    u;
    int         n_scan;

    strncpy(local, line_p, sizeof(local) - 1U);
    local[sizeof(local) - 1U] = (char)0;
    App_Cmd_TrimInPlace(local);
    if (local[0U] == (char)0) {
        return;
    }
    App_Cmd_ToLowerInPlace(local);

    if ((strcmp(local, "help") == 0) || (strcmp(local, "?") == 0)) {
        LOG_INFO("help: help|?  ver  status  pump 0-100|pump off  valve open 0-3  valve close[ 0-3]  (run|stop: reserved, not impl)");
        return;
    }
    if (strcmp(local, "ver") == 0) {
        LOG_INFO("ver=%s build=%s %s", APP_VER_STR, APP_BUILD_DATE, APP_BUILD_TIME);
        return;
    }
    if (strcmp(local, "status") == 0) {
        uint32_t tick     = Bsp_Time_NowMs();
        uint16_t drop     = Bsp_Usart1_RxDropCnt();
        uint16_t errc     = Bsp_Usart1_RxErrCnt();
        uint16_t pperm    = Bsp_Tim2Pwm_PumpPermilleGet();
        bool     p_on     = Bsp_Relay_PumpGetEnergized();

        LOG_INFO("tick_ms=%lu permille=%u pump_rly=%c rx_drop=%u rx_err=%u err_long=%lu", (unsigned long)tick,
                 (unsigned)pperm, p_on ? '1' : '0', (unsigned)drop, (unsigned)errc, (unsigned long)s_cmd_err_long_cnt);
        LOG_INFO("v0123: %c%c%c%c", Bsp_Relay_ValveGetEnergized(0U) ? '1' : '0', Bsp_Relay_ValveGetEnergized(1U) ? '1' : '0',
                 Bsp_Relay_ValveGetEnergized(2U) ? '1' : '0', Bsp_Relay_ValveGetEnergized(3U) ? '1' : '0');
        return;
    }
    if (strcmp(local, "run") == 0) {
        LOG_ERR("err: not implemented");
        return;
    }
    if (strcmp(local, "stop") == 0) {
        LOG_ERR("err: not implemented");
        return;
    }
    if (strcmp(local, "pump off") == 0) {
        Bsp_Tim2Pwm_PumpPermilleSet(0U);
        Bsp_Relay_PumpSetEnergize(false);
        LOG_INFO("ok: pump off");
        return;
    }
    n_scan = sscanf(local, "pump %d", &n);
    if (n_scan == 1) {
        if (n < 0 || n > 100) {
            LOG_ERR("err: bad args (0-100 or off)");
            return;
        }
        {
            uint16_t perm = (uint16_t)((uint32_t)n * 10U);
            Bsp_Tim2Pwm_PumpPermilleSet(perm);
            Bsp_Relay_PumpSetEnergize(n > 0);
        }
        LOG_INFO("ok: pump duty=%d%% (permille=%u)", n, (unsigned)((uint32_t)n * 10U));
        return;
    }
    n_scan = sscanf(local, "valve open %u", &u);
    if (n_scan == 1) {
        if (u > 3U) {
            LOG_ERR("err: bad args (0-3)");
            return;
        }
        Bsp_Relay_ValveOpenSingle((uint8_t)u);
        LOG_INFO("ok: valve open %u (exclusive)", u);
        return;
    }
    if (strcmp(local, "valve close") == 0) {
        Bsp_Relay_AllValvesOff();
        LOG_INFO("ok: all valves off");
        return;
    }
    n_scan = sscanf(local, "valve close %u", &u);
    if (n_scan == 1) {
        if (u > 3U) {
            LOG_ERR("err: bad args (0-3)");
            return;
        }
        Bsp_Relay_ValveOff((uint8_t)u);
        LOG_INFO("ok: valve close %u", u);
        return;
    }

    LOG_ERR("err: unknown_cmd");
}

/**
 * @brief  复位命令解析器内部状态
 * @note   行缓冲、超长丢弃标志、行过长计数、无换行空闲计时的基准均清；
 *         在 App_Init 中在 USART 就绪后调用一次即可
 */
void App_CmdParser_Init(void)
{
    s_line_len         = 0U;
    s_skip_to_nl       = false;
    s_cmd_err_long_cnt = 0U;
    s_line_last_rx_ms  = 0U;
    (void)memset(s_line_buf, 0, sizeof(s_line_buf));
}

/**
 * @brief  从 USART1 环形缓冲取字节、拼行并在收到换行或空闲超时后提交
 * @note   以 '\\r'/'\\n' 为行尾；行超长则 s_skip_to_nl 丢弃到下一换行并 s_cmd_err_long_cnt++；
 *         无换行时若距上次收字节满 APP_CMD_LINE_IDLE_MS 也视为一行结束（无尾换行发串工具）
 *         主循环中需周期性调用
 */
void App_CmdParser_Tick(void)
{
    uint8_t  b;
    uint16_t i;
    char    *buf;

    while (Bsp_Usart1_TryGetC(&b) == (bool)true) {
        if (s_skip_to_nl) {
            if (b == (uint8_t)'\r' || b == (uint8_t)'\n') {
                s_skip_to_nl = false;
            }
            continue;
        }
        if (b == (uint8_t)'\r' || b == (uint8_t)'\n') {
            s_line_buf[s_line_len] = (char)0;
            if (s_line_len > 0U) {
                App_Cmd_HandleLine(s_line_buf);
            }
            s_line_len = 0U;
            (void)memset(s_line_buf, 0, sizeof(s_line_buf));
            continue;
        }
        if (s_line_len < (uint16_t)(APP_CMDPARSER_LINE_MAX - 1U)) {
            s_line_buf[s_line_len] = (char)b;
            s_line_len++;
            s_line_last_rx_ms = Bsp_Time_NowMs();
        } else {
            s_line_buf[APP_CMDPARSER_LINE_MAX - 1U] = (char)0;
            s_cmd_err_long_cnt++;
            s_skip_to_nl   = true;
            s_line_len     = 0U;
            buf = s_line_buf;
            for (i = 0U; i < (uint16_t)sizeof(s_line_buf); i++) {
                buf[i] = (char)0;
            }
            LOG_ERR("err: line_too_long");
        }
    }
    /* 无换行时：在空闲 APP_CMD_LINE_IDLE_MS 后按一行提交 */
    if (s_line_len > 0U && !s_skip_to_nl) {
        uint32_t now_ms = Bsp_Time_NowMs();
        if ((uint32_t)(now_ms - s_line_last_rx_ms) >= APP_CMD_LINE_IDLE_MS) {
            s_line_buf[s_line_len] = (char)0;
            App_Cmd_HandleLine(s_line_buf);
            s_line_len = 0U;
            (void)memset(s_line_buf, 0, sizeof(s_line_buf));
        }
    }
}

/**
 * @brief  自启动以来因单行超过 APP_CMDPARSER_LINE_MAX-1 而被丢弃的累计次数
 * @return 超长行事件计数，供 status 等调试输出
 */
uint32_t App_CmdParser_CmdErrLongGet(void)
{
    return s_cmd_err_long_cnt;
}
