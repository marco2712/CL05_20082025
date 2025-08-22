#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>

using namespace std;

const long long N = 100000000; // 100 millones

vector<int> generarArreglo(long long N, int max_val = 10) {
    vector<int> arr(N);
    for (long long i = 0; i < N; i++) arr[i] = rand() % max_val;
    return arr;
}

int main() {
    srand(time(0));
    vector<int> arr = generarArreglo(N);

    long long sum = 0;

    clock_t start_time = clock();  

    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; i++) {
        sum += arr[i];
    }

    clock_t end_time = clock();  

    double cpu_time = double(end_time - start_time) / CLOCKS_PER_SEC;

    cout << "Suma total = " << sum << endl;
    cout << "Tiempo CPU = " << cpu_time << " segundos" << endl;

    return 0;
}
