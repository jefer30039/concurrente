#include "queue.h"
#include <stdlib.h>

void queue_init(Queue *q, int capacity) {
    q->buf = (Passenger*)malloc(sizeof(Passenger) * capacity);
    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->size = 0;
    q->closed = 0;
    pthread_mutex_init(&q->mtx, NULL);
    pthread_cond_init(&q->not_empty, NULL);
}

void queue_destroy(Queue *q) {
    if (q->buf) free(q->buf);
    pthread_mutex_destroy(&q->mtx);
    pthread_cond_destroy(&q->not_empty);
}

int queue_enqueue(Queue *q, Passenger p) {
    int ok = 0;
    pthread_mutex_lock(&q->mtx);
    if (!q->closed && q->size < q->capacity) {
        q->buf[q->tail] = p;
        q->tail = (q->tail + 1) % q->capacity;
        q->size++;
        ok = 1;
        pthread_cond_signal(&q->not_empty);
    }
    pthread_mutex_unlock(&q->mtx);
    return ok;
}

int queue_dequeue(Queue *q, Passenger *out) {
    pthread_mutex_lock(&q->mtx);
    // si está vacía pero no cerrada, el hilo espera
    while (q->size == 0 && !q->closed) {
        pthread_cond_wait(&q->not_empty, &q->mtx);
    }
    if (q->size == 0 && q->closed) {
        //si está vacía y cerrada, no habrán más procesos
        pthread_mutex_unlock(&q->mtx);
        return 0;
    }
    *out = q->buf[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->size--;
    pthread_mutex_unlock(&q->mtx);
    return 1;
}

void queue_close(Queue *q) {
    pthread_mutex_lock(&q->mtx);
    q->closed = 1;
    pthread_cond_broadcast(&q->not_empty);
    pthread_mutex_unlock(&q->mtx);
}
