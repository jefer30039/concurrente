CC=gcc
CFLAGS=-Wall -Wextra -O3 -march=native
OMPFLAGS=-fopenmp
OUTDIR=output

.PHONY: all clean run-par run-par-noout run-sec

all: $(OUTDIR)/main_paralelo $(OUTDIR)/main_secuencial

$(OUTDIR):
	mkdir -p $(OUTDIR)

$(OUTDIR)/main_paralelo: main_paralelo.c | $(OUTDIR)
	$(CC) $(CFLAGS) $(OMPFLAGS) $< -o $@

$(OUTDIR)/main_secuencial: main_secuencial.c | $(OUTDIR)
	$(CC) $(CFLAGS) $< -o $@

run-par: $(OUTDIR)/main_paralelo
	$(OUTDIR)/main_paralelo

run-par-noout: $(OUTDIR)/main_paralelo
	@echo "Using OMP_NUM_THREADS=$${OMP_NUM_THREADS:-auto}"
	OMP_NUM_THREADS=$${OMP_NUM_THREADS:-8} $(OUTDIR)/main_paralelo --no-output

run-sec: $(OUTDIR)/main_secuencial
	$(OUTDIR)/main_secuencial

clean:
	rm -f $(OUTDIR)/main_paralelo $(OUTDIR)/main_secuencial heat_output.csv heat_output.vtk