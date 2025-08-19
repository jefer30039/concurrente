#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int contador = 0;

void func_hilo(){
	for (int i = 0; i < 1000000; i++) {
		contador++;
	}
}

typedef struct PthreadD{
	int ID;

};

int main(){
	int num_cores = (int)sysconf(_SC_NPROCESSORS_ONLN);
	pthread_t threads[num_cores];

	for (int i = 0; i < num_cores; i++) {
		pthread_create(&threads[i], NULL, (void *)func_hilo, NULL);
	}
	
	for (int i = 0; i < num_cores; i++) {
		pthread_join(threads[i], NULL);
	}
	
	printf("El valor del contador es: %d\n", contador);
	return 0;

}