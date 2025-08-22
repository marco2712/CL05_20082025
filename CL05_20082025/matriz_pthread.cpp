#include <iostream>
#include <pthread.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>   // alternativa moderna
#include <iomanip>

using namespace std;

const int N = 400;   // row A
const int M = 400;   // column A & row B
const int P = 400;   // column B
const int NUM_THREADS = 8;

vector<vector<int>> A(N, vector<int>(M));
vector<vector<int>> B(M, vector<int>(P));
vector<vector<int>> C(N, vector<int>(P, 0));

struct ThreadData {
    int start_row, end_row;
};

void* multiply_rows(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    for (int i = data->start_row; i < data->end_row; i++) {
        for (int j = 0; j < P; j++) {
            int sum = 0;
            for (int k = 0; k < M; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
    pthread_exit(NULL);
}

void generarMatrices() {
    srand(time(0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            A[i][j] = rand() % 10;

    for (int i = 0; i < M; i++)
        for (int j = 0; j < P; j++)
            B[i][j] = rand() % 10;
}

int main() {
    generarMatrices();
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int chunk_size = N / NUM_THREADS;

    // Medir tiempo real con std::chrono
    auto start = chrono::high_resolution_clock::now();

    for (int t = 0; t < NUM_THREADS; t++) {
        thread_data[t].start_row = t * chunk_size;
        thread_data[t].end_row = (t == NUM_THREADS - 1) ? N : (t + 1) * chunk_size;
        pthread_create(&threads[t], NULL, multiply_rows, (void*)&thread_data[t]);
    }

    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "Multiplicación de matrices completada." << endl;
    cout << fixed << setprecision(6)
         << "Tiempo real = " << elapsed.count() << " segundos" << endl;

    return 0;
}
