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

void reader(shared_data* data) {
    while (true) {
        // Wait for an item to be available and acquire the mutex
        sem_wait(&data->full);
        sem_wait(&data->mutex);

        // Read from the shared memory
        cout << "Reader read: " << data->message << endl;

        // If the message is "quit", exit the loop
        if (strcmp(data->message, "quit") == 0) {
            sem_post(&data->mutex);
            sem_post(&data->empty);
            break;
        }

        // Release the mutex and signal that a slot is now empty
        sem_post(&data->mutex);
        sem_post(&data->empty);

        sleep(1); 
    }
}

int main(){
    const char* name = "/myshm";
    size_t size_of_memory = sizeof(shared_data);

    // Open the shared memory object
    int shared_mem_object = shm_open(name, O_RDWR, 0666);

    // Map the shared memory object to the process's address space
    shared_data* memory_location_ptr = (shared_data*) mmap(0, size_of_memory, PROT_READ | PROT_WRITE, MAP_SHARED, shared_mem_object, 0);

    // Start the reading process
    reader(memory_location_ptr);
    munmap(memory_location_ptr, size_of_memory);
    close(shared_mem_object);
    shm_unlink(name);
    return 0;

}