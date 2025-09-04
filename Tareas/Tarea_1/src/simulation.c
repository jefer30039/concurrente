#include "simulation.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <linux/time.h>

typedef struct WorkerArgs {
    int counter_id;
    Simulation *sim;
} WorkerArgs;

static void *worker_thread(void *arg) {
    WorkerArgs *wa = (WorkerArgs*)arg;
    Simulation *s = wa->sim;
    Passenger p;
    while (queue_dequeue(&s->queue, &p)) {
        pthread_mutex_lock(&s->result_mtx);
        int slot = s->served_count++; // conteo de pasajeros atendidos
        if (slot < s->n_passengers) {
            s->served_order[slot] = p.id;//pasajero atendido con su respectivo id
        }s->served_by[p.id] = wa->counter_id;
        pthread_mutex_unlock(&s->result_mtx);
        //simulación de los tiempos de servicio
        usleep((unsigned int)p.service_ms * 1000);
    }return NULL;
}

void sim_init(Simulation *s, int N, int M, unsigned int seed) {
    //se asignan tanto el numero de pasajeros como el counters
    s->n_passengers = N;
    s->n_counters = M;
    queue_init(&s->queue, N);
    s->served_by = (int*)calloc(N, sizeof(int));
    s->served_order = (int*)calloc(N, sizeof(int));
    s->service_ms_by_id = (int*)calloc(N, sizeof(int));
    s->served_count = 0;
    pthread_mutex_init(&s->result_mtx, NULL);
    //inicialización de pasajeros con tiempos de servicio aleatorios, se usa randr para evitar condiciones de carrera
    unsigned int local = seed;
    for (int i = 0; i < N; ++i) {
        int ms = (int)(rand_r(&local) % 100) + 1;
        Passenger p = { .id = i, .service_ms = ms };
        s->service_ms_by_id[i] = ms;
        if (!queue_enqueue(&s->queue, p)) {
            fprintf(stderr, "Queue is full while enqueuing passenger %d\n", i);
            exit(1);
        }
    }
    //se cierra la cola para saber que no habrá más pasajeros
    queue_close(&s->queue);
}

void sim_run(Simulation *s) {
    //tiempo de inicio
    clock_gettime(CLOCK_MONOTONIC, &s->t_start);
    pthread_t *threads = (pthread_t*)malloc(sizeof(pthread_t) * s->n_counters);
    WorkerArgs *args = (WorkerArgs*)malloc(sizeof(WorkerArgs) * s->n_counters);
    for (int i = 0; i < s->n_counters; ++i) {
        args[i].counter_id = i;
        args[i].sim = s;
        if (pthread_create(&threads[i], NULL, worker_thread, &args[i]) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    for (int i = 0; i < s->n_counters; ++i) {
        pthread_join(threads[i], NULL);
    }
    free(threads);
    free(args);

    //tiempo de finalización
    clock_gettime(CLOCK_MONOTONIC, &s->t_end);
    long start_ns = s->t_start.tv_sec * 1000000000LL + s->t_start.tv_nsec;
    long end_ns   = s->t_end.tv_sec   * 1000000000LL + s->t_end.tv_nsec;
    double total_ms = (end_ns - start_ns) / 1e6;

    /*printf("\n*** Airport simulation ***\n");
    printf("Passengers: %d\nCounters: %d\n", s->n_passengers, s->n_counters);
    for (int i = 0; i < s->served_count; ++i) {
        int pid = s->served_order[i];
        int cid = s->served_by[pid];
        int ms  = s->service_ms_by_id[pid];
        printf(" #%d: passenger %d served by counter %d (service %d ms)\n",
               i+1, pid, cid, ms);
    }*/
    printf("Total execution time: %.3f ms\n", total_ms);
}

void sim_destroy(Simulation *s) {
    queue_destroy(&s->queue);
    free(s->served_by);
    free(s->served_order);
    free(s->service_ms_by_id);
    pthread_mutex_destroy(&s->result_mtx);
}
