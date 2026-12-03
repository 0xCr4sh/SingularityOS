#pragma once

#define CIRCULAR_QUEUE_SIZE 128

#include <stddef.h>
#include <kernel/defs.h>
#include <stdint.h>

struct circular_queue {
    uint64_t head;
    uint64_t tail;
    uint64_t occupied_bytes;
    unsigned char data[CIRCULAR_QUEUE_SIZE];
};

void circular_queue_init(struct circular_queue* queue);

bool circular_queue_enqueue(struct circular_queue* queue, void* data, size_t data_size);

bool circular_queue_dequeue(struct circular_queue* queue, void* destination, size_t data_size);

void* circular_queue_peek(struct circular_queue* queue);

bool circular_queue_is_full(struct circular_queue* queue);

bool circular_queue_is_empty(struct circular_queue* queue);

void circular_queue_clear(struct circular_queue* queue);