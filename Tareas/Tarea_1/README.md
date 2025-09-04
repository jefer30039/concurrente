**Airport Check-In Simulation**

**Integrantes:**

Adrián Arias Vargas - C30749

Jeferson Marín - C24549

**Diseño**

El programa trabaja con 2 mutex y una variable de condición. Un mútex es para controlar el acceso de los counters a la cola y el otro mutex y la variable se utilizan para proteger la cola. Además la estructura de cola circular permite respetar el FIFO.

![](https://git.ucr.ac.cr/JEFERSON.MARIN/concurrente/-/blob/main/Tareas/Tarea_1/Diagrama.jpg)

**Parametros**

Para ajustar los paramatros de numero de pasajeros y counters se puede cambiar la linea 22 del makefile en el siguiente formato: ./$(TARGET) x y z donde 
x = numero de pasajeros
y = numero de counters
z = semilla para tiempos aleatorios

**Comandos para correr**

/make - Compila el programa
/make clean - Borra los objetos
/make run: Corre el programa 

**Resultados**

El programa muestra una mejora de tiempo significativa al aumentar el numero de counters, esto es mas notorio hasta llegar al numero de nucleos de la computadora, despues de esto se ve una mejora menor.


