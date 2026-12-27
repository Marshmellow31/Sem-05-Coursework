#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

using namespace std;

const int NUM_THREADS = 5;

// Barrier synchronization variables
int arrived_count = 0;                  // Tracks how many threads reached the barrier
pthread_mutex_t barrier_mutex;          // Mutex to protect arrived_count
pthread_cond_t barrier_cond;            // Condition variable to make threads wait / broadcast wake up
pthread_mutex_t print_lock;             // Mutex to keep console output readable

// Custom barrier wait function (WITHOUT using pthread_barrier_t)
void barrier_wait(int thread_id) {
    // 1. Lock the barrier mutex
    pthread_mutex_lock(&barrier_mutex);

    arrived_count++;

    pthread_mutex_lock(&print_lock);
    cout << "Thread " << thread_id << " arrived at the barrier ("
         << arrived_count << "/" << NUM_THREADS << " threads arrived)" << endl;
    pthread_mutex_unlock(&print_lock);

    // 2. Check if this is the last thread
    if (arrived_count == NUM_THREADS) {
        // The last thread wakes up ALL waiting threads!
        pthread_mutex_lock(&print_lock);
        cout << "\n>>> All " << NUM_THREADS << " threads have arrived! Barrier is released! <<<\n" << endl;
        pthread_mutex_unlock(&print_lock);

        pthread_cond_broadcast(&barrier_cond);
    } else {
        // 3. Otherwise, wait until all threads arrive
        while (arrived_count < NUM_THREADS) {
            pthread_cond_wait(&barrier_cond, &barrier_mutex);
        }
    }

    // 4. Unlock the barrier mutex
    pthread_mutex_unlock(&barrier_mutex);
}

// Thread function simulating work then waiting at the barrier
void* thread_function(void* arg) {
    int id = *(int*)arg;

    // Step 1: Starting message
    pthread_mutex_lock(&print_lock);
    cout << "Thread " << id << " started processing phase..." << endl;
    pthread_mutex_unlock(&print_lock);

    // Step 2: Random sleep (100ms - 400ms) to simulate work
    int delay = (100 + rand() % 300) * 1000; // microseconds
    usleep(delay);

    // Step 3: Wait at the barrier
    barrier_wait(id);

    // Step 4: Completion message after crossing the barrier
    pthread_mutex_lock(&print_lock);
    cout << "Thread " << id << " crossed the barrier and completed execution!" << endl;
    pthread_mutex_unlock(&print_lock);

    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    cout << "=== Question 4: Custom Thread Barrier Synchronization ===" << endl;
    cout << "Simulating barrier for " << NUM_THREADS << " concurrent threads.\n" << endl;

    // Initialize mutexes and condition variable
    pthread_mutex_init(&barrier_mutex, NULL);
    pthread_cond_init(&barrier_cond, NULL);
    pthread_mutex_init(&print_lock, NULL);

    // Create 5 concurrent threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    // Wait for all 5 threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    cout << "\nAll threads have successfully crossed the barrier and finished!" << endl;

    // Clean up resources
    pthread_mutex_destroy(&barrier_mutex);
    pthread_cond_destroy(&barrier_cond);
    pthread_mutex_destroy(&print_lock);

    return 0;
}
