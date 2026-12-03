#include "circular_queue.h"
#include <kernel/lib/memory/memory.h>

void circular_queue_init(struct circular_queue* queue) {
    if (!queue) return;

    memset(queue, 0, sizeof(struct circular_queue));
}

bool circular_queue_enqueue(struct circular_queue* queue, void* data, size_t data_size) {
    if (!queue || !data || !data_size || 
        queue->occupied_bytes == CIRCULAR_QUEUE_SIZE || data_size > CIRCULAR_QUEUE_SIZE - queue->occupied_bytes) 
        return false;

    unsigned char* bdata = (unsigned char*) data;
    for (size_t i = 0; i < data_size; i++) {
        queue->data[queue->head] = bdata[i];
        queue->head = (queue->head + 1) % CIRCULAR_QUEUE_SIZE;
        queue->occupied_bytes++;
    }

    return true;
}

bool circular_queue_dequeue(struct circular_queue* queue, void* destination, size_t data_size) {
    if (!queue || !destination || !data_size || queue->occupied_bytes < data_size) return false;


    unsigned char* destinationb = (unsigned char*) destination;
    for (size_t i = 0; i < data_size; i++) {
        destinationb[i] = queue->data[queue->tail];
        queue->tail = (queue->tail + 1) % CIRCULAR_QUEUE_SIZE;
        queue->occupied_bytes--;
    }

    return true;
}

void* circular_queue_peek(struct circular_queue* queue) {
    if (!queue || queue->occupied_bytes == 0) return nullptr;

    return &queue->data[queue->tail];
}

bool circular_queue_is_full(struct circular_queue* queue) {
    if (!queue) return false;

    return queue->occupied_bytes == CIRCULAR_QUEUE_SIZE;
}

bool circular_queue_is_empty(struct circular_queue* queue){
    if (!queue) return false;

    return queue->occupied_bytes == 0;
}

void circular_queue_clear(struct circular_queue* queue) {
    if (!queue) return;

    queue->head = 0;
    queue->tail = 0;
    queue->occupied_bytes = 0;
}