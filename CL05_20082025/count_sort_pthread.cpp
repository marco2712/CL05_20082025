#include <iostream>
#include <pthread.h>
#include <cstdlib>
#include <cstring>
#include <ctime>
using namespace std;

struct ThreadData {
    int* a;
    int* temp;
    int n;
    int start;
    int end;
};

void* thread_count_sort(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    int* a = data->a;
    int* temp = data->temp;
    int n = data->n;

    for (int i = data->start; i < data->end; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (a[j] < a[i])
                count++;
            else if (a[j] == a[i] && j < i)
                count++;
        }
        temp[count] = a[i];
    }
    pthread_exit(NULL);
}

void Count_sort_pthread(int a[], int n, int thread_count) {
    pthread_t* threads = new pthread_t[thread_count];
    ThreadData* thread_data = new ThreadData[thread_count];
    int* temp = new int[n];

    int chunk = n / thread_count;
    for (int t = 0; t < thread_count; t++) {
        thread_data[t].a = a;
        thread_data[t].temp = temp;
        thread_data[t].n = n;
        thread_data[t].start = t * chunk;
        thread_data[t].end = (t == thread_count - 1) ? n : (t + 1) * chunk;

        pthread_create(&threads[t], NULL, thread_count_sort, (void*)&thread_data[t]);
    }

    for (int t = 0; t < thread_count; t++) {
        pthread_join(threads[t], NULL);
    }

    memcpy(a, temp, n * sizeof(int));
    delete[] temp;
    delete[] threads;
    delete[] thread_data;
}

int main() {
    int n = 10000;  // tamaño del arreglo
    int* arr = new int[n];
    srand(time(0));
    for (int i = 0; i < n; i++) arr[i] = rand() % 10000;

    clock_t start_time = clock();
    Count_sort_pthread(arr, n, 4);
    clock_t end_time = clock();

    double cpu_time = double(end_time - start_time) / CLOCKS_PER_SEC;
    cout << "Ordenado con pthread en " << cpu_time << " segundos" << endl;

    delete[] arr;
    return 0;
}
