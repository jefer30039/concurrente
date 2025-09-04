## Integrantes:

Adrián Arias Vargas - **C30749**

Jeferson Marín - **C24549**

# Airport Check-In Simulation

### Descripcion del problema:
Simular la operación de los mostradores de registro en un aeropuerto. Los pasajeros llegan y deben ser atendidos por un número limitado de mostradores, cada uno atendido por un agente de la aerolínea.

- Existen **N pasajeros** que necesitan realizar el registro.
- Existen **M counters (agentes)** disponibles para atenderlos.
- Cada pasajero requiere un tiempo variable para ser procesado (entre 1 y 100 ms).
- Si todos los mostradores están ocupados, los pasajeros deben esperar en una cola.
- El sistema debe ejecutarse hasta que todos los pasajeros hayan completado el registro.
- La simulación debe ser paralelizada utilizando hilos **POSIX (pthreads)**.


## Diseño:

El programa implementa un esquema de sincronización basado en dos mutex y una variable de condición. El primer mutex se utiliza para regular el acceso de los contadores a la cola, mientras que el segundo mutex, en conjunto con la variable de condición, se encarga de garantizar la protección y consistencia de la misma. Asimismo, la utilización de una estructura de cola circular asegura el cumplimiento de la política FIFO, preservando el orden de llegada de los elementos.

## Parametros

Para ajustar los paramatros de numero de pasajeros y counters se puede cambiar la linea 22 del makefile en el siguiente formato: 

    ./$(TARGET) x y z

Donde:

- **x** = numero de pasajeros
- **y** = numero de counters
- **z** = semilla para tiempos aleatorios


## Comandos para correr

Compilar el programa

    make

Borrar los objetos:

    make clean

Correr el programa:

    make run

## Resultados

El programa evidencia una mejora significativa en los tiempos de ejecución al incrementar el número de counters. Este efecto es particularmente notable mientras el número de counters aumenta hasta igualar la cantidad de núcleos disponibles en el procesador. A partir de este punto, el incremento adicional de counters produce únicamente mejoras marginales en el rendimiento.

