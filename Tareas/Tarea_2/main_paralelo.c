#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#define N 100
#define NUM_STEPS 1000

// Macro para acceder al arreglo linealizado (N*N es el tamaño de cada "capa")
#define INDEX(i, j, k) ((i) * N * N + (j) * N + (k))

double* allocate_3d_array ();
void check_allocation (double *arr);

/**
 * @brief Asigna memoria dinamca para arreglo 3D (N x N x N)
 * @return Puntero al inicio del bloque de memoria asignado, NULL si falla la asignacion
 */
double* allocate_3d_array () {
    size_t total_elements = (size_t)N * N * N;
    double *arr = (double *) malloc (total_elements * sizeof(double));
    check_allocation(arr);
    return arr;
}

/**
 * @brief Verifica si la asignacion de memoria falla y termina el programa en ese caso
 * @param arr Puntero al bloque de memoria asignado
 */
void check_allocation (double *arr) {
    if (arr == NULL) {
        fprintf (stderr, "Error: Memory allocation failed\n");
        exit (EXIT_FAILURE);
    }
}

/**
 * @brief Funcion para inicializar arreglos con condiciones de frontera
 * @param arr Puntero al bloque de memoria asignado
 */
void initialize(double* array) {
    double boundary_sum = 100.0 * 6 + 0.0; // 6 caras a 100, 1 a 0
    double average = boundary_sum / 7.0;

    // Paraleliza la inicialización completa: cada celda se escribe de forma independiente
    #pragma omp parallel for collapse(3) schedule(static)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                // Condiciones de frontera
                if (i == 0 || i == N-1 || j == 0 || j == N-1 || k == 0 || k == N-1) {
                    if (k == N-1) array[INDEX(i,j,k)] = 0.0; // cara posterior
                    else array[INDEX(i,j,k)] = 100.0;
                } else {
                    array[INDEX(i,j,k)] = average;
                }
            }
        }
    }
}

/**
 * @brief Realiza un paso del stencil 6 puntos en 3D
 * @param old_array Arreglo 3D con los valores actuales
 * @param new_array Arreglo 3D donde se almacenan los nuevos valores
 */
void stencil_step(double* old_array, double* new_array) {
    // Cada iteración escribe en una celda distinta de new_array y solo lee de old_array -> seguro para paralelizar
    #pragma omp parallel for collapse(3) schedule(static)
    for (int i = 1; i < N-1; i++) {
        for (int j = 1; j < N-1; j++) {
            for (int k = 1; k < N-1; k++) {
                new_array[INDEX(i,j,k)] = (
                    old_array[INDEX(i+1,j,k)] +
                    old_array[INDEX(i-1,j,k)] +
                    old_array[INDEX(i,j+1,k)] +
                    old_array[INDEX(i,j-1,k)] +
                    old_array[INDEX(i,j,k+1)] +
                    old_array[INDEX(i,j,k-1)]
                ) / 6.0;
            }
        }
    }
}

/**
 * @brief Copia los valores de un arreglo 3D a otro
 * @param src Arreglo 3D fuente
 * @param dest Arreglo 3D destino
 */
void copy_array(double* src, double* dest) {
    // Copia de celdas internas (las fronteras permanecen fijas). Independiente por celda.
    #pragma omp parallel for collapse(3) schedule(static)
    for (int i = 1; i < N-1; i++) {
        for (int j = 1; j < N-1; j++) {
            for (int k = 1; k < N-1; k++) {
                dest[INDEX(i,j,k)] = src[INDEX(i,j,k)];
            }
        }
    }
}

/**
 * @brief Libera la memoria asignada para un arreglo 3D
 * @param array Arreglo 3D a liberar
 */
void free_array(double* array) {
    free(array);
}

/**
 * @brief Escribe los datos del arreglo 3D en un archivo CSV para Paraview
 * @param array Arreglo 3D con los datos
 * @param filename Nombre del archivo de salida
 */
void write_data_for_paraview(double* array, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error al abrir el archivo");
        return;
    }

    // Escribir encabezado
    fprintf(fp, "x,y,z,temperature\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                fprintf(fp, "%d,%d,%d,%f\n", i, j, k, array[INDEX(i,j,k)]);
            }
        }
    }

    fclose(fp);
}

/**
 * @brief Escribe los datos como un volumen VTK (legacy) tipo STRUCTURED_POINTS
 * @param array Arreglo linealizado (N x N x N) con los datos
 * @param filename Nombre del archivo .vtk de salida
 */
void write_vtk_structured_points(double* array, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        perror("Error al abrir el archivo VTK");
        return;
    }

    // Cabecera VTK legacy ASCII
    fprintf(fp, "# vtk DataFile Version 3.0\n");
    fprintf(fp, "Heat3D\n");
    fprintf(fp, "ASCII\n");
    fprintf(fp, "DATASET STRUCTURED_POINTS\n");
    fprintf(fp, "DIMENSIONS %d %d %d\n", N, N, N);
    fprintf(fp, "ORIGIN 0 0 0\n");
    fprintf(fp, "SPACING 1 1 1\n");
    fprintf(fp, "POINT_DATA %d\n", N * N * N);
    fprintf(fp, "SCALARS temperature double 1\n");
    fprintf(fp, "LOOKUP_TABLE default\n");

    // VTK espera que X sea el índice más rápido: i (x), luego j (y), luego k (z)
    for (int k = 0; k < N; ++k) {
        for (int j = 0; j < N; ++j) {
            for (int i = 0; i < N; ++i) {
                fprintf(fp, "%.17g\n", array[INDEX(i,j,k)]);
            }
        }
    }

    fclose(fp);
}

/**
 * @brief Funcion principal
 */
int main(int argc, char** argv) {

    int write_outputs = 1; // por defecto escribe archivos
    if (argc > 1 && (strcmp(argv[1], "--no-output") == 0)) {
        write_outputs = 0;
    }

    printf("Allocating arrays...\n");

    double* array_old = allocate_3d_array();
    double* array_new = allocate_3d_array();

    double t0 = omp_get_wtime();
    initialize(array_old);

    int threads = 1;
    #pragma omp parallel
    {
        #ifdef _OPENMP
        #pragma omp single
        {
            threads = omp_get_num_threads();
        }
        #endif

        for (int step = 0; step < NUM_STEPS; step++) {
            // stencil_step(array_old, array_new);
            #pragma omp for collapse(3) schedule(static)
            for (int i = 1; i < N-1; i++) {
                for (int j = 1; j < N-1; j++) {
                    for (int k = 1; k < N-1; k++) {
                        array_new[INDEX(i,j,k)] = (
                            array_old[INDEX(i+1,j,k)] +
                            array_old[INDEX(i-1,j,k)] +
                            array_old[INDEX(i,j+1,k)] +
                            array_old[INDEX(i,j-1,k)] +
                            array_old[INDEX(i,j,k+1)] +
                            array_old[INDEX(i,j,k-1)]
                        ) / 6.0;
                    }
                }
            }

            // copy_array(array_new, array_old);
            #pragma omp for collapse(3) schedule(static)
            for (int i = 1; i < N-1; i++) {
                for (int j = 1; j < N-1; j++) {
                    for (int k = 1; k < N-1; k++) {
                        array_old[INDEX(i,j,k)] = array_new[INDEX(i,j,k)];
                    }
                }
            }
        }
    }

    double t1 = omp_get_wtime();
    double elapsed = t1 - t0;
    printf("Compute done in %.3f s with %d thread(s).\n", elapsed, threads);

    if (write_outputs) {
        printf("Writing output files...\n"); 
        write_data_for_paraview(array_old, "heat_output.csv");
        write_vtk_structured_points(array_old, "heat_output.vtk");
    } else {
        printf("Skipping output files (--no-output).\n");
    }

    free_array(array_old);
    free_array(array_new);

    printf("Done.\n");

    return 0;
}