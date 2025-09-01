#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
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
    pthread_mutex_t mutex;
    pthread_cond_t condVar;

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condVar, NULL);

    //cada hilo productor agrega un valor al array
    for(int i=0; i<4; i++){
        pthread_create(&productores[i], NULL, productor, (void*)&array[i]);
    }
    for(int i=0; i<4; i++){
        pthread_join(productores[i], NULL);
        printf("Valor producido: %d\n", array[i]);
    }

    //cada hilo consumidor imprime y borra un valor en el array
    for(int i=0; i<4; i++){
        pthread_create(&consumidores[i], NULL, consumidor, (void*)&array[i]);
    }
    for(int i=0; i<4; i++){
        pthread_join(consumidores[i], NULL);
    }

    return 0;
}