/**
 * @file    cmd_parser.h
 * @brief   串口行协议解析与分发（专篇 V2.0；**仅** 调 Bsp/日志，不裸写 HAL）
 */
#ifndef CMD_PARSER_H
#define CMD_PARSER_H

#include <stdint.h>

void     App_CmdParser_Init(void);
void     App_CmdParser_Tick(void);
uint32_t App_CmdParser_CmdErrLongGet(void);

#endif /* CMD_PARSER_H */
