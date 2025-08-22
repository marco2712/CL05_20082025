#include <iostream>
#include <pthread.h>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

const long long N = 100000000; 
const int NUM_THREADS = 8;

long long global_sum = 0;
pthread_mutex_t mutex_sum;

struct ThreadData {
    long long start, end;
    vector<int>* arr;
};

void* partial_sum(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    long long local_sum = 0;

    for (long long i = data->start; i < data->end; i++) {
        local_sum += (*(data->arr))[i];
    }

    pthread_mutex_lock(&mutex_sum);
    global_sum += local_sum;
    pthread_mutex_unlock(&mutex_sum);

    pthread_exit(NULL);
}

vector<int> generarArreglo(long long N, int max_val = 10) {
    vector<int> arr(N);
    for (long long i = 0; i < N; i++) arr[i] = rand() % max_val;
    return arr;
}

int main() {
    srand(time(0));
    vector<int> arr = generarArreglo(N);

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    pthread_mutex_init(&mutex_sum, NULL);

    long long chunk_size = N / NUM_THREADS;

    clock_t start_time = clock(); 

    for (int t = 0; t < NUM_THREADS; t++) {
        thread_data[t].start = t * chunk_size;
        thread_data[t].end = (t == NUM_THREADS - 1) ? N : (t + 1) * chunk_size;
        thread_data[t].arr = &arr;
        pthread_create(&threads[t], NULL, partial_sum, (void*)&thread_data[t]);
    }

    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    clock_t end_time = clock(); 

    pthread_mutex_destroy(&mutex_sum);

    double cpu_time = double(end_time - start_time) / CLOCKS_PER_SEC;

    cout << "Suma total = " << global_sum << endl;
    cout << "Tiempo CPU = " << cpu_time << " segundos" << endl;

    return 0;
}
