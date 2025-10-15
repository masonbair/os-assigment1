#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <semaphore.h>
#include <cstring>

using namespace std;


struct shared_data {
    sem_t empty; // Amount of empty slots in buffer
    sem_t full;  // Amount of items in buffer
    sem_t mutex; // Ensure mutual exclusion
    char message[256];
};

//FUnctions for writing to the shared memory
void writer(shared_data* data) {
    while (true) {

        // Wait for an empty slot and acquire the mutex
        sem_wait(&data->empty);
        sem_wait(&data->mutex);

        // Write to the shared memory
        cin.getline(data->message, 256);  //Reads in user input

        // If the user types "quit", exit the loop
        if (strcmp(data->message, "quit") == 0) {
            sem_post(&data->mutex);
            sem_post(&data->full);
            break;
        }

        cout << "Writer wrote: " << data->message << endl;

        // Release the mutex and signal that a new item is available
        sem_post(&data->mutex);
        sem_post(&data->full);

        sleep(1); // Simulate time taken to produce an item
    }
}

int main(){
    const char* name = "/myshm";

    int shared_mem_object = shm_open(name, O_CREAT | O_RDWR, 0666);
    ftruncate(shared_mem_object, sizeof(shared_data));
    shared_data* data = (shared_data*) mmap(0, sizeof(shared_data), PROT_READ | PROT_WRITE, MAP_SHARED, shared_mem_object, 0);

    sem_init(&data->empty, 1, 1);
    sem_init(&data->full, 1, 0); // Initially, buffer is empty (0)
    sem_init(&data->mutex, 1, 1);

    // starts the process
    writer(data);
    munmap(data, sizeof(shared_data));
    close(shared_mem_object);
    return 0;
}