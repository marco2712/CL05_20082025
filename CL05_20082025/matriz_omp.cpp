#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>
using namespace std;

const int N = 400;
const int M = 400;
const int P = 400;

vector<vector<int>> generarMatriz(int filas, int cols) {
    vector<vector<int>> mat(filas, vector<int>(cols));
    for (int i = 0; i < filas; i++)
        for (int j = 0; j < cols; j++)
            mat[i][j] = rand() % 10;
    return mat;
}

int main() {
    srand(time(NULL));
    vector<vector<int>> A = generarMatriz(N, M);
    vector<vector<int>> B = generarMatriz(M, P);
    vector<vector<int>> C(N, vector<int>(P, 0));

    double start_time = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < P; j++) {
            int sum = 0;
            for (int k = 0; k < M; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }

    double end_time = omp_get_wtime();
    cout << "Multiplicación de matrices." << endl;
    cout << "Tiempo real = " << (end_time - start_time) << " segundos" << endl;

    return 0;
}
