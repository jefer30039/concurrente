#include <stdio.h>
#include <pthread.h>

int main(){
	pthread_t hilo1, hilo2;
	pthread_create(&hilo1, NULL, (void *)printf, "Hello world - hilo 1\n");
	pthread_create(&hilo2, NULL, (void *)printf, "Hello world - hilo 2\n");
	pthread_join(hilo1, NULL);
	pthread_join(hilo2, NULL);

	return 0;
}