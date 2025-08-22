#include <iostream>
#include <cstdlib>
#include <omp.h>

using namespace std;

int m, n, thread_count;
double** A;
double* x;
double* y;

void OpenMP_mat_vect() {
    #pragma omp parallel for num_threads(thread_count)
    for (int i = 0; i < m; i++) {
        y[i] = 0.0;
        for (int j = 0; j < n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cout << "Uso: " << argv[0] << " <filas> <columnas> <threads>\n";
        return 1;
    }
    
    m = strtol(argv[1], NULL, 10);
    n = strtol(argv[2], NULL, 10);
    thread_count = strtol(argv[3], NULL, 10);
    
    // Asignar memoria
    A = new double*[m];
    for (int i = 0; i < m; i++) A[i] = new double[n];
    x = new double[n];
    y = new double[m];
    
    // Inicializar datos aleatorios
    srand(time(NULL));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            A[i][j] = rand() % 10;
    
    for (int j = 0; j < n; j++)
        x[j] = rand() % 5;
    
    // Multiplicar
    double start = omp_get_wtime();
    OpenMP_mat_vect();
    double end = omp_get_wtime();
    
    cout << "Tiempo: " << end - start << " segundos\n";
    
    // Mostrar resultado si es pequeño
    if (m <= 10) {
        cout << "Resultado:\n";
        for (int i = 0; i < m; i++)
            cout << y[i] << " ";
        cout << "\n";
    }
    
    // Liberar memoria
    for (int i = 0; i < m; i++) delete[] A[i];
    delete[] A;
    delete[] x;
    delete[] y;
    
    return 0;
}