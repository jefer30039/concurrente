clean:
	rm -f pi

compile1: clean
	g++ -fopenmp 1_pi_paralelo.cpp -o pi

compile2: clean
	g++ -fopenmp 2_pi_paralelo_critical.cpp -o pi

compile3: clean
	g++ -fopenmp 3_pi_paralelo_reduction.cpp -o pi

rebuild: clean compile

run:
	./pi