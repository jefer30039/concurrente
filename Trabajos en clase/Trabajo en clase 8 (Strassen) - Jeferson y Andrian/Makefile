CXX = g++
CXXFLAGS = -O3 -std=c++17
OPENMP = -fopenmp

all: par

par: strassen
	@echo "Versión paralela (par) lista."

strassen: strassen.cpp
	$(CXX) $(CXXFLAGS) $(OPENMP) strassen.cpp -o strassen

seq: clean_seq
	$(CXX) $(CXXFLAGS) strassen.cpp -o strassen_seq
	@echo "Versión secuencial (seq) lista."

clean:
	rm -f strassen strassen_seq

clean_seq:
	rm -f strassen_seq