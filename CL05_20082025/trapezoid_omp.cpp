#include <iostream>
#include <cstdlib>
#include <cmath>
#include <omp.h>

using namespace std;

double f(double x) {
    return x * x;  // Función a integrar: x^2
}

double Trap_openmp(double a, double b, int n, int thread_count) {
    double h = (b - a) / n;
    double total_int = 0.0;
    
    #pragma omp parallel for num_threads(thread_count) reduction(+:total_int)
    for (int i = 0; i < n; i++) {
        double x_i = a + i * h;
        double x_next = a + (i + 1) * h;
        total_int += (f(x_i) + f(x_next)) / 2.0 * h;
    }
    
    return total_int;
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        cout << "Uso: " << argv[0] << " <a> <b> <n> <threads>\n";
        return 1;
    }
    
    double a = strtod(argv[1], NULL);
    double b = strtod(argv[2], NULL);
    int n = strtol(argv[3], NULL, 10);
    int thread_count = strtol(argv[4], NULL, 10);
    
    cout << "Regla del Trapecio (OpenMP)\n";
    cout << "Integral de " << a << " a " << b << " con " << n << " trapecios\n";
    cout << "Threads: " << thread_count << "\n";
    
    double start = omp_get_wtime();
    double total_int = Trap_openmp(a, b, n, thread_count);
    double end = omp_get_wtime();
    
    cout << "Resultado: " << total_int << "\n";
    cout << "Tiempo: " << end - start << " segundos\n";
    
    return 0;
}