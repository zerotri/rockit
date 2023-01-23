#ifndef ZERO_QUEUE_INCLUDED
#define ZERO_QUEUE_INCLUDED
#include "zero_atomic.h"

#include <string.h>

#if defined(_WIN32)
#define ZERO_QUEUE_WINDOWS (1)
#elif defined(__APPLE__)
#define ZERO_QUEUE_APPLE (1)
#else
#define ZERO_QUEUE_LINUX (1)
#endif

#define ZERO_QUEUE_MALLOC(x) malloc(x)
#define ZERO_QUEUE_FREE(x) free(x)

// definition


// SPSC

struct zero_mpsc_queue_t {
    ZERO_ATOMIC(size_t) count;
    ZERO_ATOMIC(size_t) head;
    size_t tail;
    size_t max;
    ZERO_ATOMIC(void*) buffer;
};

struct zero_mpsc_queue_t* zero_mpsc_queue_create(struct zero_mpsc_queue_t *queue, size_t size);
void zero_mpsc_queue_destroy(struct zero_mpsc_queue_t *queue);
bool zero_mpsc_queue_push(struct zero_mpsc_queue_t *queue, void* data);
void* zero_mpsc_queue_pop(struct zero_mpsc_queue_t *queue);
size_t zero_mpsc_queue_count(struct zero_mpsc_queue_t *queue);
size_t zero_mpsc_queue_size(struct zero_mpsc_queue_t *queue);


// MPSC

struct zero_mpsc_queue_t {
    ZERO_ATOMIC(size_t) count;
    ZERO_ATOMIC(size_t) head;
    size_t tail;
    size_t max;
    ZERO_ATOMIC(void*) buffer;
};

struct zero_mpsc_queue_t* zero_mpsc_queue_create(struct zero_mpsc_queue_t *queue, size_t size);
void zero_mpsc_queue_destroy(struct zero_mpsc_queue_t *queue);
bool zero_mpsc_queue_push(struct zero_mpsc_queue_t *queue, void* data);
void* zero_mpsc_queue_pop(struct zero_mpsc_queue_t *queue);
size_t zero_mpsc_queue_count(struct zero_mpsc_queue_t *queue);
size_t zero_mpsc_queue_size(struct zero_mpsc_queue_t *queue);

// implementation
#ifdef ZERO_FIBER_IMPL
#define ZERO_FIBER_IMPL_INCLUDED (1)

struct zero_mpsc_queue_t* zero_mpsc_queue_create(struct zero_mpsc_queue_t *queue, size_t size) {
    if(!queue) {
        queue = (zero_mpsc_queue_t*) ZERO_QUEUE_MALLOC(sizeof(zero_mpsc_queue_t));
    }
    memset(queue, 0, sizeof(zero_mpsc_queue_t));
    queue->buffer = ZERO_QUEUE_MALLOC(size * sizeof(void*));
    queue->max = size;
}

void zero_mpsc_queue_destroy(struct zero_mpsc_queue_t *queue) {
    if(queue && queue->buffer) {
        ZERO_QUEUE_FREE((void*)queue->buffer);
    }
}
bool zero_mpsc_queue_push(struct zero_mpsc_queue_t *queue, void* data) {
    size_t position = ZERO_ATOMIC_INCREMENT(&queue->count);
    if(position >= queue->max) {
        ZERO_ATOMIC_DECREMENT(&queue->count);
        return false;
    }

    size_t head = ZERO_ATOMIC_INCREMENT(&queue->head);
    return ZERO_ATOMIC_CAS(&queue->buffer[head % queue->max], data) == NULL;
}
void* zero_mpsc_queue_pop(struct zero_mpsc_queue_t *queue) {
    void *tail = ZERO_ATOMIC_SWAP(&queue->buffer[queue->tail], NULL);
    if(!tail) {
        return NULL;
    }

    queue->tail = (queue->tail + 1) % queue->max;
    size_t count = ZERO_ATOMIC_DECREMENT(&queue->count);
    return tail;
}
size_t zero_mpsc_queue_count(struct zero_mpsc_queue_t *queue) {
    return ZERO_ATOMIC_LOAD(&queue->count);
}
size_t zero_mpsc_queue_size(struct zero_mpsc_queue_t *queue) {
    return queue->max;
}

#endif // ZERO_FIBER_IMPL
#endif // ZERO_QUEUE_INCLUDED