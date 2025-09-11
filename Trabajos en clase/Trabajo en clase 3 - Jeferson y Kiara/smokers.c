#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define TOBACCO 0
#define PAPER 1
#define MATCHES 2
#define ROUNDS 10

sem_t agent_sem;
sem_t smoker_sem[3];
sem_t table_mutex;

int table[3] = {0, 0, 0}; // Ingredientes en la mesa
int rounds_completed = 0;

void* agent(void* arg) {
    while (rounds_completed < ROUNDS) {
        sem_wait(&agent_sem);

        sem_wait(&table_mutex);
        int first = rand() % 3;
        int second;
        do {
            second = rand() % 3;
        } while (second == first);

        table[first] = 1;
        table[second] = 1;

        printf("\n[Agente] Coloca %s y %s en la mesa.\n",
            first == TOBACCO ? "tabaco" : first == PAPER ? "papel" : "fósforos",
            second == TOBACCO ? "tabaco" : second == PAPER ? "papel" : "fósforos");

        int missing = 3 - (first + second);
        sem_post(&smoker_sem[missing]);

        sem_post(&table_mutex);
        sleep(1);
    }

    // Señal para terminar a los fumadores
    for (int i = 0; i < 3; i++) {
        sem_post(&smoker_sem[i]);
    }

    return NULL;
}

void* smoker(void* arg) {
    int id = *(int*)arg;
    while (1) {
        sem_wait(&smoker_sem[id]);

        sem_wait(&table_mutex);
        if (rounds_completed >= ROUNDS) {
            sem_post(&table_mutex);
            break;
        }

        if (table[(id + 1) % 3] && table[(id + 2) % 3]) {
            table[0] = table[1] = table[2] = 0;
            printf("[Fumador %d] Hace un cigarro y empieza a fumar.\n", id);
            sleep(2);
            printf("[Fumador %d] Terminó de fumar.\n", id);
            rounds_completed++;
            sem_post(&agent_sem);
        }
        sem_post(&table_mutex);
    }
    return NULL;
}

int main() {
    pthread_t agent_thread;
    pthread_t smoker_threads[3];
    int smoker_ids[3] = {0, 1, 2};

    sem_init(&agent_sem, 0, 1);
    sem_init(&table_mutex, 0, 1);
    for (int i = 0; i < 3; i++) {
        sem_init(&smoker_sem[i], 0, 0);
    }

    pthread_create(&agent_thread, NULL, agent, NULL);
    for (int i = 0; i < 3; i++) {
        pthread_create(&smoker_threads[i], NULL, smoker, &smoker_ids[i]);
    }

    pthread_join(agent_thread, NULL);
    for (int i = 0; i < 3; i++) {
        pthread_join(smoker_threads[i], NULL);
    }

    printf("\n10 cigarrillos fumados.\n");
    return 0;
}

