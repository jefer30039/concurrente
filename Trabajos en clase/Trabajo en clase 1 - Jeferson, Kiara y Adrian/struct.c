#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

typedef struct {
	int contador;
} DatosCompartidos;

void* func_hilo(void* arg){
	DatosCompartidos* datos = (DatosCompartidos*)arg;
	for (int i = 0; i < 1000000; i++) {
		datos->contador++;
	}
	return NULL;
}

int main(){
	int num_cores = (int)sysconf(_SC_NPROCESSORS_ONLN);
	pthread_t threads[num_cores];
	DatosCompartidos datos;
	datos.contador = 0;

	for (int i = 0; i < num_cores; i++) {
		pthread_create(&threads[i], NULL, func_hilo, &datos);
	}
    
	for (int i = 0; i < num_cores; i++) {
		pthread_join(threads[i], NULL);
	}
    
	printf("El valor del contador es: %d\n", datos.contador);
	return 0;

}