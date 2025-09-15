#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_FILOSOFOS 5
#define PENSANDO 0
#define COMIENDO 1

pthread_mutex_t tenedores[NUM_FILOSOFOS];
pthread_mutex_t mutex_impresion;
int estado_filosofos[NUM_FILOSOFOS];

void imprimir_estados() {
    pthread_mutex_lock(&mutex_impresion);
    printf("\nEstado actual:\n");
    for (int i = 0; i < NUM_FILOSOFOS; i++) {
        printf("Filósofo %d: %s\n", i+1, 
               estado_filosofos[i] == COMIENDO ? "Comiendo" : "Pensando");
    }
    printf("-----------------------\n\n");
    pthread_mutex_unlock(&mutex_impresion);
}

void anunciar_disponibilidad(int id_filosofo, int puede_comer) {
    pthread_mutex_lock(&mutex_impresion);
    int izquierda = (id_filosofo + NUM_FILOSOFOS - 1) % NUM_FILOSOFOS;
    int derecha = (id_filosofo + 1) % NUM_FILOSOFOS;
    
    if (puede_comer) {
        printf("Filósofo %d terminó de comer. Ahora los filósofos %d y %d pueden comer si lo desean.\n",
               id_filosofo+1, izquierda+1, derecha+1);
    } else {
        printf("Filósofo %d comenzó a comer. Los filósofos %d y %d no pueden comer.\n",
               id_filosofo+1, izquierda+1, derecha+1);
    }
    pthread_mutex_unlock(&mutex_impresion);
}

void* filosofo(void* numero) {
    int id = *(int*)numero;
    int tenedor_izquierdo = id;
    int tenedor_derecho = (id + 1) % NUM_FILOSOFOS;
    int primer_tenedor, segundo_tenedor;
    
    // Estrategia para evitar deadlock
    if (id % 2 == 0) {
        primer_tenedor = tenedor_izquierdo;
        segundo_tenedor = tenedor_derecho;
    } else {
        primer_tenedor = tenedor_derecho;
        segundo_tenedor = tenedor_izquierdo;
    }
    
    while (1) {
        // Fase de pensamiento
        estado_filosofos[id] = PENSANDO;
        imprimir_estados();
        usleep((rand() % 1000 + 500) * 1000);
        
        // Adquirir tenedores
        pthread_mutex_lock(&tenedores[primer_tenedor]);
        pthread_mutex_lock(&tenedores[segundo_tenedor]);
        
        // Fase de comida
        estado_filosofos[id] = COMIENDO;
        anunciar_disponibilidad(id, 0);
        imprimir_estados();
        usleep((rand() % 1000 + 500) * 1000);
        
        // Liberar tenedores
        pthread_mutex_unlock(&tenedores[primer_tenedor]);
        pthread_mutex_unlock(&tenedores[segundo_tenedor]);
        
        estado_filosofos[id] = PENSANDO;
        anunciar_disponibilidad(id, 1);
        imprimir_estados();
    }
    return NULL;
}

int main() {
    pthread_t hilos_filosofos[NUM_FILOSOFOS];
    int identificadores[NUM_FILOSOFOS];
    
    srand(time(NULL));
    
    // Inicialización de mutexes
    pthread_mutex_init(&mutex_impresion, NULL);
    for (int i = 0; i < NUM_FILOSOFOS; i++) {
        pthread_mutex_init(&tenedores[i], NULL);
        estado_filosofos[i] = PENSANDO;
    }
    
    printf("Inicio\n");
    
    // Crear hilos para cada filósofo
    for (int i = 0; i < NUM_FILOSOFOS; i++) {
        identificadores[i] = i;
        pthread_create(&hilos_filosofos[i], NULL, filosofo, &identificadores[i]);
    }
    
    // Esperar a que todos los hilos terminen
    for (int i = 0; i < NUM_FILOSOFOS; i++) {
        pthread_join(hilos_filosofos[i], NULL);
    }
    
    // Limpieza de recursos
    for (int i = 0; i < NUM_FILOSOFOS; i++) {
        pthread_mutex_destroy(&tenedores[i]);
    }
    pthread_mutex_destroy(&mutex_impresion);
    
    return 0;
}