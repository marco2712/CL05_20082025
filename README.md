# Programas de Programación Paralela (Pthreads y OpenMP)

Este repositorio contiene implementaciones en C++ de diferentes algoritmos usando **Pthreads** y **OpenMP**, con el fin de comparar rendimiento y eficiencia en programación paralela.

---

## 📌 Resumen de Comandos

| Programa | Compilación | Ejecución |
|----------|-------------|-----------|
| **Productor-Consumidor (Pthreads)** | `g++ -o producer_consumir producer_consumir_pthread.cpp -lpthread` | `./producer_consumir` |
| **Productor-Consumidor (OpenMP)** | `g++ -o producer_consumer_omp producer_consumir_opm.cpp -fopenmp` | `./producer_consumer_omp 4` |
| **Multiplicación Matrices Grande - 800x800 (OpenMP)** | `g++ -o matriz_omp matriz_omp.cpp -fopenmp` | `./matriz_omp` |
| **Multiplicación Matrices Grande - 800x800 (Pthreads)** | `g++ -o matriz_pthread matriz_pthread.cpp -pthread` | `./matriz_pthread` |
| **Trapecio (Pthreads)** | `g++ -o trap_pthread trapezoid_pthread.cpp -pthread` | `./trap_pthread 0 1 1000000 4` |
| **Trapecio (OpenMP)** | `g++ -o trap_omp trapezoid_omp.cpp -fopenmp` | `./trap_omp 0 1 1000000 4` |
| **Count Sort (Pthreads)** | `g++ -o count_sort_pthread count_sort_pthread.cpp -lpthread` | `./count_sort_pthread` |
| **Count Sort (OpenMP)** | `g++ -o count_sort_omp count_sort_omp.cpp -fopenmp` | `./count_sort_omp` |
| **Suma de Arreglos (Pthreads con Mutex)** | `g++ -o pthread_mutex pthread_mutex.cpp -pthread` | `./pthread_mutex` |
| **Suma de Arreglos (OpenMP con Reduction)** | `g++ -o omp_time omp_time.cpp -fopenmp` | `./omp_time` |
| **Multiplicación Matrices Pequeña - 12x12 con 8 hilos (Pthreads)** | `g++ -o matriz_mul_pthread matriz_mul_pthread.cpp -pthread` | `./matriz_mul_pthread 12 12 8` |
| **Multiplicación Matrices Pequeña - 12x12 con 8 hilos (OpenMP)** | `g++ -o matriz_mul_omp matriz_mul_omp.cpp -fopenmp` | `./matriz_mul_omp 12 12 8` |

---

## 📌 Descripción de Programas

### 🔹 Productor-Consumidor
- Implementación con **Pthreads** usando sincronización manual.
- Implementación con **OpenMP** aprovechando directivas paralelas.
- Se prueba con 4 hilos en el caso de OpenMP.

---

### 🔹 Multiplicación de Matrices (800x800)
- **OpenMP**: paralelización del triple bucle con `#pragma omp parallel for`.
- **Pthreads**: división de filas entre hilos de manera manual.
- Comparación de tiempos de ejecución en matrices grandes.

---

### 🔹 Regla del Trapecio (Integración Numérica)
- **Pthreads**: se distribuye el cálculo de áreas parciales entre hilos.
- **OpenMP**: paralelización automática con reducción.
- Ejemplo de ejecución con 1,000,000 intervalos y 4 hilos.

---

### 🔹 Count Sort
- **Pthreads**: conteo de elementos con sincronización.
- **OpenMP**: paralelización del conteo con directivas.
- Permite analizar escalabilidad en algoritmos de ordenamiento.

---

### 🔹 Suma de Arreglos Grandes
- **Pthreads** con `pthread_mutex_t` para sincronizar el acceso a la suma global.
- **OpenMP** con `reduction(+:sum)` que simplifica y optimiza el cálculo.
- Demuestra eficiencia de OpenMP frente a la gestión manual de exclusión mutua.

---

### 🔹 Multiplicación de Matrices Pequeñas (12x12 con 8 hilos)
- **Pthreads**: cada hilo procesa un bloque de filas de la matriz.
- **OpenMP**: uso de directivas para dividir automáticamente el trabajo.
- Ideal para observar cómo en problemas pequeños la sobrecarga de hilos puede superar el beneficio.

---

## ⚡ Requisitos
- Compilador `g++` con soporte para **Pthreads** y **OpenMP**.
- Sistema Linux recomendado (probado en Ubuntu).
- Comandos deben ejecutarse en la terminal dentro de la carpeta del proyecto.

---

## 📊 Notas
- Algunos programas requieren parámetros adicionales (ej. número de hilos, tamaño de intervalos).
- Los tamaños de matrices y arreglos pueden modificarse directamente en el código.
- El análisis comparativo de tiempos está documentado en el informe asociado.
