#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

#define MAX_RESOURCES 5

// Shared variable: finite number of available resources
int available_resources = MAX_RESOURCES;

// Binary semaphore to prevent race conditions
sem_t mutex_lock;

/*
 * Function to decrease resources.
 * If not enough resources are available, the thread waits (blocks)
 * until another thread returns resources.
 */
int decrease_count(int count) {
    while (true) {
        // Step 1: Lock before checking shared data
        sem_wait(&mutex_lock);

        // Step 2: Check if enough resources are available
        if (available_resources >= count) {
            available_resources -= count;
            cout << "Allocated " << count << " resources. (Remaining: "
                 << available_resources << ")" << endl;

            // Step 3: Unlock and return success
            sem_post(&mutex_lock);
            return 0;
        }

        // If not enough resources, unlock so others can return resources!
        sem_post(&mutex_lock);

        // Sleep briefly and check again (blocking behavior)
        sleep(1);
    }
}

/*
 * Function to increase resources.
 */
int increase_count(int count) {
    // Step 1: Lock
    sem_wait(&mutex_lock);

    // Step 2: Add back resources
    available_resources += count;
    cout << "Returned " << count << " resources. (Available now: "
         << available_resources << ")" << endl;

    // Step 3: Unlock
    sem_post(&mutex_lock);
    return 0;
}

// Thread function representing a process
void* process_function(void* arg) {
    int id = *(int*)arg;
    int needed_resources;

    // Different processes ask for different amounts of resources
    if (id == 1) needed_resources = 3;
    else if (id == 2) needed_resources = 3;
    else needed_resources = 2;

    cout << "Process " << id << " requesting " << needed_resources << " resources..." << endl;
    decrease_count(needed_resources);

    cout << "Process " << id << " running with " << needed_resources << " resources." << endl;
    sleep(2);

    cout << "Process " << id << " finished and returning " << needed_resources << " resources..." << endl;
    increase_count(needed_resources);

    return NULL;
}

int main() {
    pthread_t thread1, thread2, thread3;
    int id1 = 1, id2 = 2, id3 = 3;

    cout << "=== Resource Management Simulation ===" << endl;
    cout << "Initial Available Resources = " << available_resources << "\n" << endl;

    // Initialize semaphore to 1
    sem_init(&mutex_lock, 0, 1);

    // Create 3 process threads
    pthread_create(&thread1, NULL, process_function, &id1);
    pthread_create(&thread2, NULL, process_function, &id2);
    pthread_create(&thread3, NULL, process_function, &id3);

    // Wait for all threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    // Destroy semaphore
    sem_destroy(&mutex_lock);

    cout << "\nAll processes finished. Final Available Resources = " << available_resources << endl;

    return 0;
}
