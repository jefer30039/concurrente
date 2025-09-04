# Airport Check-In Simulation

## Integrantes:

Adrián Arias Vargas - C30749

Jeferson Marín - C24549

## Diseño:

El programa trabaja con 2 mutex y una variable de condición. Un mútex es para controlar el acceso de los counters a la cola y el otro mutex y la variable se utilizan para proteger la cola. Además la estructura de cola circular permite respetar el FIFO.

![](https://github.com/jefer30039/DETERMINAR/blob/main/resources/Screenshot.png)

## Parametros

Para ajustar los paramatros de numero de pasajeros y counters se puede cambiar la linea 22 del makefile en el siguiente formato: ./$(TARGET) x y z donde 
- x = numero de pasajeros
- y = numero de counters
- z = semilla para tiempos aleatorios


## Comandos para correr

Compilar el programa

    make

Borrar los objetos:

    make clean

Correr el programa:

    make run

## Resultados

El programa muestra una mejora de tiempo significativa al aumentar el numero de counters, esto es mas notorio hasta llegar al numero de nucleos de la computadora, despues de esto se ve una mejora menor.


