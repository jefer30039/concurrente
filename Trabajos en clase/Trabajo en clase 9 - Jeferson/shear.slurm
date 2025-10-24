#!/bin/bash
#SBATCH --job-name=shear_sort
#SBATCH --output=output_shear_%j.txt
#SBATCH --error=error_shear_%j.txt
#SBATCH --time=00:05:00
#SBATCH --partition=short
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --mem=2G

echo "Ejecutando Shear Sort en Kabré"

#Tamaño de la matriz (M x M)
MATRIX_SIZE=512

#Ejecutar con diferentes números de hilos para ver el speedup y eficiencia
for THREADS in 1 2 4 8 12 16
do
    echo ""
    echo ">>> Ejecutando con $THREADS hilos <<<"
    export OMP_NUM_THREADS=$THREADS
    ./shear $MATRIX_SIZE
done
echo "---------------------------------------------"
echo "Finalizado"