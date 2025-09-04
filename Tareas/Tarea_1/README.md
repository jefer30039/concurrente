Integrantes: 
Adrián Arias Vargas - C30749
Jeferson Marín - C24549

El programa trabaja con 2 mutex y una variable de condición. Un mútex es para controlar el acceso de los counters a la cola y el otro mutex y la variable se utilizan para proteger la cola. Además la estructura de cola circular permite respetar el FIFO.

Desde el makefile se puede ajustar el número de pasajeros, número de counters y la semilla a utilizar para generación aleatoria de tiempos.

Para ejecutar solamente se hace el make para generar los objetos y luego de haber ajustado los parametros deseados en el make se puede ejecutar con make run.