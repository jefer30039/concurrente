#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <stdint.h>

void *imprimir(void *arg) {
	char *message = "Hello, World! - hilo ";
	printf("%s", message);
	printf("%ld\n", (intptr_t)arg);
	return NULL;
}

int main(){

	int num_cores = (int)sysconf(_SC_NPROCESSORS_ONLN);
	printf("Número de núcleos: %d\n", num_cores);
	pthread_t threads[num_cores];
	for (int i = 0; i < num_cores; i++) {
		pthread_create(&threads[i], NULL, imprimir, (void *)(intptr_t)(i+1));
	}
	for (int i = 0; i < num_cores; i++) {
		pthread_join(threads[i], NULL);
	}
	return 0;
}

