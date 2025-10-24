#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

static inline void swap_int(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

// Odd-Even Sort paralelo
void odd_even_sort_omp(int *arr, int n) {
    if (n <= 1) return;

    int swapped;
    do {
        swapped = 0;

        // Fase impar (índices 1-2, 3-4, ...)
        #pragma omp parallel for default(none) shared(arr, n) reduction(|:swapped) schedule(static)
        for (int i = 1; i < n - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                swap_int(&arr[i], &arr[i + 1]);
                swapped |= 1;
            }
        }

        // Fase par (índices 0-1, 2-3, ...)
        #pragma omp parallel for default(none) shared(arr, n) reduction(|:swapped) schedule(static)
        for (int i = 0; i < n - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                swap_int(&arr[i], &arr[i + 1]);
                swapped |= 1;
            }
        }

    } while (swapped);
}

#ifdef DEMO
int main(void) {
    int arr[] = {7, 3, 5, 2, 9, 1, 4, 8, 6};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    odd_even_sort_omp(arr, n);

    for (int i = 0; i < n; ++i) printf("%d ", arr[i]);
    printf("\n");
    return 0;
}
#endif