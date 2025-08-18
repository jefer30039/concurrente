#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void *imprimir (void *arg, void *n) {
	char *message = "Hello, World! - hilo ";
	printf("%s", message);
	printf("%d\n", (int)arg);
}

int main(){

	int num_cores = (int)sysconf(_SC_NPROCESSORS_ONLN);
	pthread_t threads[num_cores];
	for (int i = 0; i < num_cores; i++) {
		pthread_create(&threads[i], NULL, (void *)imprimir, (void *)i+1);
	}
	for (int i = 0; i < num_cores; i++) {
		pthread_join(threads[i], NULL);
	}
	return 0;
}

