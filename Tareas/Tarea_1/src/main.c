#include "simulation.h"
#include <stdio.h>
#include <stdlib.h>

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s <N_passengers> <M_counters> [seed]\n", prog);
    fprintf(stderr, "Example:\n  %s 100 4 42\n", prog);
}

int main(int argc, char **argv) {
    if (argc < 3 || argc > 4) {
        usage(argv[0]);
        return 1;
    }
    int N = atoi(argv[1]);
    int M = atoi(argv[2]);
    unsigned int seed = (argc == 4) ? (unsigned int)strtoul(argv[3], NULL, 10) : 12345u;

    if (N <= 0 || M <= 0) {
        usage(argv[0]);
        return 1;
    }

    Simulation sim;
    sim_init(&sim, N, M, seed);
    sim_run(&sim);
    sim_destroy(&sim);
    return 0;
}
