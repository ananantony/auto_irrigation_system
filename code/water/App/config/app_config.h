/**
 * @file    app_config.h
 * @brief   编译期常量（UPPER_SNAKE + 模块前缀），统一集中
 * @note    本文件仅 #define；不放任何类型定义
 */
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* ---------------- 就绪窗与心跳 ---------------- */
#define APP_READY_WINDOW_MS                 1500U
#define APP_HEARTBEAT_NORMAL_MS             500U    /* 1 Hz：翻转周期 500ms */
#define APP_HEARTBEAT_WATERING_MS           150U    /* 3.3 Hz：翻转周期 150ms */
#define APP_HEARTBEAT_LOG_PERIOD_MS         1000U   /* 串口心跳行间隔 */

/* ---------------- 配置默认值（灌溉） ---------------- */
#define CFG_DEFAULT_D_MIN_PERMILLE          100U
#define CFG_DEFAULT_D_MAX_PERMILLE          500U
#define CFG_D_MAX_ABS_PERMILLE              800U    /* 软顶的硬上限 */
#define CFG_DEFAULT_T_ZONE_SEC              60U
#define CFG_DEFAULT_PREFILL_MS              500U
#define CFG_DEFAULT_BLOWOFF_MS              800U

/* ---------------- 环形缓冲 ---------------- */
#define BSP_USART1_TX_RING_SIZE             256U
#define BSP_USART1_RX_RING_SIZE             128U
#define APP_CMDPARSER_LINE_MAX              128U
/* 行尾无 CR/LF 时：自上一接收字节起超过该毫秒数则按一行提交（兼容未发换行的串口工具） */
#define APP_CMD_LINE_IDLE_MS                100U

/* ---------------- 日志 ---------------- */
#define UTIL_LOG_LINE_MAX                   160U    /* 单条 vsnprintf 栈缓冲 */

/* ---------------- 互锁门限 ---------------- */
#define SAFETY_RX_OVERRUN_WARN              32U

#endif /* APP_CONFIG_H */
