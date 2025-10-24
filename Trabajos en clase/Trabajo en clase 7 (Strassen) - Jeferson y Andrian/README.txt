Grupo: 
    Adrián Arias Vargas C30749 
    Jeferson Marin Porras C24549

Para compilar el programa en paralelo utilizar:
    make par
    ./strassen N 

Para compilar el programa en secuencial utilizar:
    make seq
    ./strassen_seq N 

Tambien para ver el cambio en el rendimiento con ciertas cantidades de threads se puede usar:
    OMP_NUM_THREADS=(numero de hilos) ./strassen N