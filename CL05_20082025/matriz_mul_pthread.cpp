#include <iostream>
#include <cstdlib>
#include <ctime>
#include <pthread.h>

using namespace std;

int m, n, thread_count;
double** A;
double* x;
double* y;

void* Pth_mat_vect(void* rank) {
    long my_rank = (long) rank;
    int local_m = m / thread_count;
    int my_first_row = my_rank * local_m;
    int my_last_row = (my_rank + 1) * local_m - 1;
    
    // El último thread toma las filas restantes
    if (my_rank == thread_count - 1) 
        my_last_row = m - 1;
    
    for (int i = my_first_row; i <= my_last_row; i++) {
        y[i] = 0.0;
        for (int j = 0; j < n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }
    
    return NULL;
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
    
    // Crear threads
    pthread_t* thread_handles = new pthread_t[thread_count];
    
    clock_t start = clock();
    
    for (long thread = 0; thread < thread_count; thread++)
        pthread_create(&thread_handles[thread], NULL, Pth_mat_vect, (void*) thread);
    
    for (long thread = 0; thread < thread_count; thread++)
        pthread_join(thread_handles[thread], NULL);
    
    clock_t end = clock();
    
    cout << "Tiempo: " << (double)(end-start)/CLOCKS_PER_SEC << " segundos\n";
    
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
    delete[] thread_handles;
    
    return 0;
}