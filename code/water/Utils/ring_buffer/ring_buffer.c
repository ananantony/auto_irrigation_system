/**
 * @file    ring_buffer.c
 * @brief   通用字节环形缓冲实现
 */
#include "ring_buffer.h"

void Util_RingBuffer_Init(Util_RingBuffer *rb_p, uint8_t *buf_p, uint16_t size)
{
    rb_p->buf_p = buf_p;
    rb_p->size  = size;
    rb_p->head  = 0U;
    rb_p->tail  = 0U;
}

bool Util_RingBuffer_Put(Util_RingBuffer *rb_p, uint8_t byte)
{
    uint16_t next_head = (uint16_t)((rb_p->head + 1U) % rb_p->size);
    if (next_head == rb_p->tail) {
        return false;
    }
    rb_p->buf_p[rb_p->head] = byte;
    rb_p->head = next_head;
    return true;
}

bool Util_RingBuffer_Get(Util_RingBuffer *rb_p, uint8_t *byte_p)
{
    if (rb_p->head == rb_p->tail) {
        return false;
    }
    *byte_p = rb_p->buf_p[rb_p->tail];
    rb_p->tail = (uint16_t)((rb_p->tail + 1U) % rb_p->size);
    return true;
}

uint16_t Util_RingBuffer_Used(const Util_RingBuffer *rb_p)
{
    uint16_t head = rb_p->head;
    uint16_t tail = rb_p->tail;
    if (head >= tail) {
        return (uint16_t)(head - tail);
    }
    return (uint16_t)(rb_p->size - (tail - head));
}

uint16_t Util_RingBuffer_Free(const Util_RingBuffer *rb_p)
{
    /* 有效容量 = size - 1（留 1 格区分空/满） */
    return (uint16_t)((rb_p->size - 1U) - Util_RingBuffer_Used(rb_p));
}
