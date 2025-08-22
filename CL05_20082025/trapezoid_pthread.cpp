#include <iostream>
#include <cstdlib>
#include <cmath>
#include <pthread.h>
#include <ctime>

using namespace std;

int thread_count;
double a, b;
int n;
double total_int = 0.0;
pthread_mutex_t mutex;

double f(double x) {
    return x * x;  // Función a integrar: x^2
}

void* Pth_trap(void* rank) {
    long my_rank = (long) rank;
    double h = (b - a) / n;
    int local_n = n / thread_count;
    double local_a = a + my_rank * local_n * h;
    double local_b = local_a + local_n * h;
    
    double local_int = (f(local_a) + f(local_b)) / 2.0;
    
    for (int i = 1; i <= local_n - 1; i++) {
        double x_i = local_a + i * h;
        local_int += f(x_i);
    }
    local_int = local_int * h;
    
    pthread_mutex_lock(&mutex);
    total_int += local_int;
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        cout << "Uso: " << argv[0] << " <a> <b> <n> <threads>\n";
        return 1;
    }
    
    a = strtod(argv[1], NULL);
    b = strtod(argv[2], NULL);
    n = strtol(argv[3], NULL, 10);
    thread_count = strtol(argv[4], NULL, 10);
    
    cout << "Regla del Trapecio\n";
    cout << "Integral de " << a << " a " << b << " con " << n << " trapecios\n";
    cout << "Threads: " << thread_count << "\n";
    
    pthread_t* thread_handles = new pthread_t[thread_count];
    pthread_mutex_init(&mutex, NULL);
    
    clock_t start = clock();
    
    for (long thread = 0; thread < thread_count; thread++)
        pthread_create(&thread_handles[thread], NULL, Pth_trap, (void*) thread);
    
    for (long thread = 0; thread < thread_count; thread++)
        pthread_join(thread_handles[thread], NULL);
    
    clock_t end = clock();
    
    cout << "Resultado: " << total_int << "\n";
    cout << "Tiempo: " << (double)(end-start)/CLOCKS_PER_SEC << " segundos\n";
    
    pthread_mutex_destroy(&mutex);
    delete[] thread_handles;
    
    return 0;
}