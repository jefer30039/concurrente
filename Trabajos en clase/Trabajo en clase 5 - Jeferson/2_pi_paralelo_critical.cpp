#include <omp.h>
#include <stdio.h>

// Definir el número de hilos
#define NUM_THREADS 4 

static long num_steps = 100000;
double step;

int main(){
    int i;
    double x, pi, sum = 0.0;
    
    step = 1.0/(double)num_steps;

    omp_set_num_threads(NUM_THREADS);
    
    double tdata = omp_get_wtime();

    //sección paralela
    #pragma omp parallel
    for(i=0; i<num_steps; i++){
        x = (i+0.5)*step;

        //sección crítica
        #pragma omp critical
        {
            sum = sum + 4.0/(1.0 + x*x);
        }
    } //termina sección paralela
    
    pi = step*sum;
    tdata = omp_get_wtime()-tdata;
    
    printf("pi = %f in %f secs\n", pi, tdata);
    
}