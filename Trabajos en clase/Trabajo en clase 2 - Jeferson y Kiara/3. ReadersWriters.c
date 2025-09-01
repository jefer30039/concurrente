#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_READERS 5
#define ARRAY_SIZE 10

// Estructura para compartir datos entre threads
typedef struct {
    int arr[ARRAY_SIZE];
    int sum;
    pthread_rwlock_t rwlock;
    int sum_count;
} shared_data_t;

// Función para lectores
void* reader(void* arg) {
    shared_data_t* shared_data = (shared_data_t*) arg;
    while (1) {
        pthread_rwlock_rdlock(&shared_data->rwlock);
        if (shared_data->sum_count >= 10) {
            pthread_rwlock_unlock(&shared_data->rwlock);
            break;
        }
        // Leer y calcular suma
        int local_sum = 0;
        printf("Lector leyendo: ");
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", shared_data->arr[i]);
            local_sum += shared_data->arr[i];
        }
        printf("\nSuma calculada: %d\n", local_sum);
        shared_data->sum_count++;
        pthread_rwlock_unlock(&shared_data->rwlock);
        usleep(100000);
    }
    return NULL;
}

// Función para escritores
void* writer(void* arg) {
    shared_data_t* shared_data = (shared_data_t*) arg;
    while (1) {
        pthread_rwlock_wrlock(&shared_data->rwlock);
        if (shared_data->sum_count >= 10) {
            pthread_rwlock_unlock(&shared_data->rwlock);
            break;
        }
        printf("Escritor modificando array...\n");
        for (int i = 0; i < ARRAY_SIZE; i++) {
			srand(time(NULL) ^ pthread_self());
            shared_data->arr[i] = rand() % 10;
        }
        pthread_rwlock_unlock(&shared_data->rwlock);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t readers[MAX_READERS], writer_thread;
    shared_data_t shared_data;
    // Inicializar array con valores
    for (int i = 0; i < ARRAY_SIZE; i++) {
        shared_data.arr[i] = i;
    }
    shared_data.sum = 0;
    shared_data.sum_count = 0;
    pthread_rwlock_init(&shared_data.rwlock, NULL);
    for (int i = 0; i < MAX_READERS; i++) {
        pthread_create(&readers[i], NULL, reader, &shared_data);
    }
    pthread_create(&writer_thread, NULL, writer, &shared_data);
    for (int i = 0; i < MAX_READERS; i++) {
        pthread_join(readers[i], NULL);
    }
    pthread_join(writer_thread, NULL);
    pthread_rwlock_destroy(&shared_data.rwlock);
    return 0;
}