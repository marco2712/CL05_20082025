#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <cstring>
#include <ctime>
using namespace std;

void Count_sort_omp(int a[], int n, int thread_count) {
    int* temp = new int[n];

    #pragma omp parallel for num_threads(thread_count) default(none) shared(a,temp,n)
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (a[j] < a[i])
                count++;
            else if (a[j] == a[i] && j < i)
                count++;
        }
        temp[count] = a[i];
    }

    memcpy(a, temp, n * sizeof(int));
    delete[] temp;
}

int main() {
    int n = 10000;  // tamaño del arreglo
    int* arr = new int[n];
    srand(time(0));
    for (int i = 0; i < n; i++) arr[i] = rand() % 10000;

    clock_t start_time = clock();
    Count_sort_omp(arr, n, 4);
    clock_t end_time = clock();

    double cpu_time = double(end_time - start_time) / CLOCKS_PER_SEC;
    cout << "Ordenado con OpenMP en " << cpu_time << " segundos" << endl;

    delete[] arr;
    return 0;
}
