#ifndef SIMULATION_H
#define SIMULATION_H

#include "queue.h"
#include <pthread.h>
#include <time.h>

typedef struct Simulation {
    int n_passengers;
    int n_counters;
    Queue queue;
    int *served_by; //se guardan los ids de los counters que atendieron a cada pasajero
    int *served_order; //pasajeros en el orden que fueron atendidos
    int served_count; //número de pasajeros atendidos
    int *service_ms_by_id;
    pthread_mutex_t result_mtx; //protege el acceso a los resultados
    struct timespec t_start;
    struct timespec t_end;
} Simulation;

void sim_init(Simulation *s, int N, int M, unsigned int seed);
void sim_run(Simulation *s);
void sim_destroy(Simulation *s);

#endif
