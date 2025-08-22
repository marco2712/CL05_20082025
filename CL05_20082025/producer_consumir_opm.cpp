#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <omp.h>
#include <unistd.h>
#include <vector>
#include <queue>

using namespace std;

const int BUFFER_SIZE = 10;
const int MAX_ITEMS = 50;

// Buffer compartido (cola)
queue<int> buffer;
omp_lock_t buffer_lock;
int items_produced = 0;
int items_consumed = 0;
bool production_finished = false;

void producer(int producer_id) {
    while (items_produced < MAX_ITEMS) {
        
        usleep(rand() % 100000); 
        
        // Intentar producir un item
        omp_set_lock(&buffer_lock);
        
        if (buffer.size() < BUFFER_SIZE && items_produced < MAX_ITEMS) {
            int item = ++items_produced;
            buffer.push(item);
            
            printf("Productor %d: Produjo item %d (Buffer: %lu/%d)\n", 
                   producer_id, item, buffer.size(), BUFFER_SIZE);
            fflush(stdout);
        }
        
        omp_unset_lock(&buffer_lock);
    }
    
    printf("Productor %d: Terminó producción\n", producer_id);
}

void consumer(int consumer_id) {
    while (true) {
        // Simular trabajo del consumidor
        usleep(rand() % 150000); // 0-150ms
        
        int item = -1;
        bool got_item = false;
        
        // Intentar consumir un item
        omp_set_lock(&buffer_lock);
        
        if (!buffer.empty()) {
            item = buffer.front();
            buffer.pop();
            items_consumed++;
            got_item = true;
            
            printf("Consumidor %d: Consumió item %d (Buffer: %lu/%d, Consumidos: %d)\n", 
                   consumer_id, item, buffer.size(), BUFFER_SIZE, items_consumed);
            fflush(stdout);
        }
        
        // Verificar si debe terminar
        bool should_exit = (items_consumed >= MAX_ITEMS);
        
        omp_unset_lock(&buffer_lock);
        
        if (should_exit) {
            break;
        }
        
        if (!got_item) {
            usleep(10000);
        }
    }
    
    printf("Consumidor %d: Terminó consumo\n", consumer_id);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Uso: " << argv[0] << " <num_threads>\n";
        cout << "Ejemplo: " << argv[0] << " 4\n";
        return 1;
    }

    int thread_count = strtol(argv[1], NULL, 10);
    
    if (thread_count < 2) {
        cout << "Error: Se necesitan al menos 2 hilos (1 productor + 1 consumidor)\n";
        return 1;
    }

    // Inicializar lock
    omp_init_lock(&buffer_lock);
    
    // Inicializar semilla aleatoria
    srand(time(NULL));
    
    printf("Iniciando simulación Productor-Consumidor\n");
    printf("Hilos: %d, Buffer: %d, Items totales: %d\n\n", 
           thread_count, BUFFER_SIZE, MAX_ITEMS);

    // Dividir hilos: mitad productores, mitad consumidores
    int num_producers = thread_count / 2;
    int num_consumers = thread_count - num_producers;
    
    printf("Productores: %d, Consumidores: %d\n\n", num_producers, num_consumers);

    #pragma omp parallel num_threads(thread_count)
    {
        int thread_id = omp_get_thread_num();
        
        if (thread_id < num_producers) {
            // Este hilo es un productor
            producer(thread_id);
        } else {
            // Este hilo es un consumidor
            consumer(thread_id - num_producers);
        }
    }

    // Destruir lock
    omp_destroy_lock(&buffer_lock);
    
    printf("\nSimulación completada!\n");
    printf("Items producidos: %d\n", items_produced);
    printf("Items consumidos: %d\n", items_consumed);
    
    return 0;
}