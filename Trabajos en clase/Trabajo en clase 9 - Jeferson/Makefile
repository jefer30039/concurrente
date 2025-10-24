#Aqui se puede definir la dimensión de la matriz
N=5

# compila la versión paralela por defecto
all: par

# versión paralela
par:
	g++ -O2 -std=c++17 -fopenmp -o shear shear.cpp

# versión secuencial
seq:
	g++ -O2 -std=c++17 -o shear_seq shear.cpp

run:
	./shear $(N)

clean:
	rm -f shear shear_seq