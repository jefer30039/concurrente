#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

int array[10000000];
int sumaGlobal = 0;
//pthread_barrier_t barrera;

typedef struct {
    int SumaLocal;
} ThreadData;

void *sumarPares(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = 0; i < 10000000; i += 2) {
        data->SumaLocal += array[i];
    }
    //pthread_barrier_wait(&barrera);
    return NULL;
}

void *sumarImpares(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = 1; i < 10000000; i += 2) {
        data->SumaLocal += array[i];
    }
    //pthread_barrier_wait(&barrera);
    return NULL;
}

int main () {
    //pthread_barrier_init(&barrera, NULL, 2);

    //genera numeros aleatorios del 1 al 10 en el array
    srand(time(NULL));
    for (int i = 0; i < 10000000; i++) {
        //array[i] = rand() % 10 + 1;
        array[i] = 1;
    }
    //imprime el array
    for (int i = 0; i < 10000000; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    pthread_t hilos[2];
    //el hilo 1 lee las pocisiones pares
    ThreadData data1 = {0};
    ThreadData data2 = {0};

    pthread_create(&hilos[0], NULL, sumarPares, &data1);
    pthread_create(&hilos[1], NULL, sumarImpares, &data2);

    // Ambos hilos han llegado a la barrera, ahora se puede imprimir la suma total
    printf("La suma de pares es: %d\n", data1.SumaLocal);
    printf("La suma de impares es: %d\n", data2.SumaLocal);
    printf("La suma total es: %d\n", data1.SumaLocal + data2.SumaLocal);

    pthread_join(hilos[0], NULL);
    pthread_join(hilos[1], NULL);
    //pthread_barrier_destroy(&barrera);
    return 0;
}
