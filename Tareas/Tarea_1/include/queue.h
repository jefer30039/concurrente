#ifndef QUEUE_H
#define QUEUE_H

#include <pthread.h>
#include <stdint.h>

//estructura de los pasajeros con sus id y respectivos tiempos de servicio necesitados
typedef struct Passenger {
    int id;
    int service_ms; //tiempo en milisegundos
} Passenger;

//estructura de la cola en forma circular con un mutex y una variable de condición para evitar condiciones de carrera y respetando fifo
typedef struct Queue {
    Passenger *buf;
    int capacity;
    int head; //indice del siguiente elemento por sacar
    int tail; //indice del siguiente elemento por meter
    int size; // tamaño actual
    int closed; // indica si la cola está cerrada
    pthread_mutex_t mtx;
    pthread_cond_t  not_empty;
} Queue;

void queue_init(Queue *q, int capacity);
void queue_destroy(Queue *q);
int queue_enqueue(Queue *q, Passenger p);
int queue_dequeue(Queue *q, Passenger *out);
void queue_close(Queue *q);

#endif
