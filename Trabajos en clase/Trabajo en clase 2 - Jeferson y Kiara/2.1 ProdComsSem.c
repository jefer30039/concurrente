#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdlib.h>

void* productor(void* arg){
    int* item = (int*) arg;
	srand(time(NULL) ^ pthread_self());
    *item = rand() % 100;
    return NULL;
}

void* consumidor(void* arg){
    int* item = (int*) arg;
    printf("Valor consumido: %d\n", *item);
    *item = 0;
    return NULL;
}

int main(){
    int array[4];
    pthread_t productores[4];
    pthread_t consumidores[4];
    sem_t semaforo;
    sem_init(&semaforo, 0, 1);
    //cada hilo productor agrega un valor al array
    for(int i=0; i<4; i++){
        pthread_create(&productores[i], NULL, productor, (void*)&array[i]);
    }
    for(int i=0; i<4; i++){
        pthread_join(productores[i], NULL);
        sem_wait(&semaforo);
        printf("Valor producido: %d\n", array[i]);
        sem_post(&semaforo);
    }

	for (int i=0; i<4; i++){
        pthread_join(productores[i], NULL);
    }

    //cada hilo consumidor imprime y borra un valor en el array
    for(int i=0; i<4; i++){
        sem_wait(&semaforo);
        pthread_create(&consumidores[i], NULL, consumidor, (void*)&array[i]);
        sem_post(&semaforo);
    }
    for(int i=0; i<4; i++){
        sem_wait(&semaforo);
        pthread_join(consumidores[i], NULL);
        sem_post(&semaforo);
    }

    sem_destroy(&semaforo);
    return 0;
}