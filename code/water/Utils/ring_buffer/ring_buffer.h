/**
 * @file    ring_buffer.h
 * @brief   通用字节环形缓冲（单生产者 / 单消费者）
 * @note    在"单 ISR 写 + 单主循读"组合下无需加锁；其它组合需自加互斥。
 */
#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t          *buf_p;
    uint16_t          size;
    volatile uint16_t head;     /* write index (producer) */
    volatile uint16_t tail;     /* read  index (consumer) */
} Util_RingBuffer;

/**
 * @brief  初始化环形缓冲
 * @param  rb_p   环形结构体
 * @param  buf_p  外部提供的字节数组
 * @param  size   字节数组长度（有效容量 = size - 1）
 */
void     Util_RingBuffer_Init(Util_RingBuffer *rb_p, uint8_t *buf_p, uint16_t size);

/**
 * @brief  放入 1 字节
 * @retval true=成功；false=满，字节被丢弃
 */
bool     Util_RingBuffer_Put(Util_RingBuffer *rb_p, uint8_t byte);

/**
 * @brief  取出 1 字节
 * @retval true=取到；false=空
 */
bool     Util_RingBuffer_Get(Util_RingBuffer *rb_p, uint8_t *byte_p);

/**
 * @brief  已占用字节数
 */
uint16_t Util_RingBuffer_Used(const Util_RingBuffer *rb_p);

/**
 * @brief  剩余可写字节数
 */
uint16_t Util_RingBuffer_Free(const Util_RingBuffer *rb_p);

#endif /* RING_BUFFER_H */
