#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <queue>
#include <unistd.h>  // para sleep()

using namespace std;

const int BUFFER_SIZE = 5;   // tamaño del buffer
const int NUM_ITEMS = 10;    // cuántos ítems producirá el productor

queue<int> buffer;
pthread_mutex_t mutexBuffer;
sem_t full, empty;

void* producer(void* arg) {
    for (int i = 1; i <= NUM_ITEMS; i++) {
        sem_wait(&empty);               
        pthread_mutex_lock(&mutexBuffer);

        buffer.push(i);
        cout << "Productor produjo: " << i << endl;

        pthread_mutex_unlock(&mutexBuffer);
        sem_post(&full);                

        sleep(1); 
    }
    pthread_exit(NULL);
}

void* consumer(void* arg) {
    for (int i = 1; i <= NUM_ITEMS; i++) {
        sem_wait(&full);                
        pthread_mutex_lock(&mutexBuffer);

        int item = buffer.front();
        buffer.pop();
        cout << "Consumidor consumió: " << item << endl;

        pthread_mutex_unlock(&mutexBuffer);
        sem_post(&empty);              

        sleep(2); 
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t prod, cons;

    pthread_mutex_init(&mutexBuffer, NULL);
    sem_init(&full, 0, 0);             // inicialmente buffer vacío
    sem_init(&empty, 0, BUFFER_SIZE);  // inicialmente todo el espacio disponible

    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    pthread_mutex_destroy(&mutexBuffer);
    sem_destroy(&full);
    sem_destroy(&empty);

    return 0;
}
