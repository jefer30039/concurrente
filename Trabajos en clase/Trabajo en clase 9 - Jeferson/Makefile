CXX = g++
CXXFLAGS = -O2 -std=c++17
OMPFLAGS = -fopenmp

TARGET = shear
SRC = shear.cpp

# compila la versión paralela por defecto
all: parallel

# versión paralela
parallel:
	$(CXX) $(CXXFLAGS) $(OMPFLAGS) -o $(TARGET) $(SRC)

# versión secuencial
sequential:
	$(CXX) $(CXXFLAGS) -o $(TARGET)_seq $(SRC)

clean:
	rm -f $(TARGET) $(TARGET)_seq