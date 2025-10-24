#!/bin/bash
#SBATCH --job-name=strassen
#SBATCH --output=strassen_%j.out
#SBATCH --error=strassen_%j.err
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --time=00:30:00
#SBATCH --mem=8G

# Ajusta OMP threads
export OMP_NUM_THREADS=16

module load gcc   # o el módulo que proporcione un g++ moderno en Kabré
#Compilar
g++ -O3 -fopenmp -std=c++17 strassen.cpp -o strassen

#se puede cambiar N según se desee (con potencias de 2)
N=1024

echo "Ejecutando Strassen N=$N threads=$OMP_NUM_THREADS"
./strassen $N