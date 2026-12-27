#include <iostream>
#include <pthread.h>

using namespace std;

// Shared global counter variable
int counter = 0;

// Mutex lock to protect the shared counter
pthread_mutex_t lock_counter;

// Thread function: increments the counter 1,000 times
void* incrementCounter(void* arg) {
    for (int i = 0; i < 1000; i++) {
        // --- Critical Section Start ---
        // Lock the mutex before updating the shared counter
        pthread_mutex_lock(&lock_counter);

        counter++;

        // Unlock the mutex after updating
        pthread_mutex_unlock(&lock_counter);
        // --- Critical Section End ---
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;

    cout << "=== Question 1: Shared Counter using Mutex ===" << endl;
    cout << "Initial counter value: " << counter << endl;

    // 1. Initialize the mutex
    pthread_mutex_init(&lock_counter, NULL);

    // 2. Create two threads
    pthread_create(&thread1, NULL, incrementCounter, NULL);
    pthread_create(&thread2, NULL, incrementCounter, NULL);

    // 3. Wait for both threads to finish execution
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // 4. Destroy the mutex as it is no longer needed
    pthread_mutex_destroy(&lock_counter);

    // 5. Print the final value of the counter
    // Each thread incremented 1,000 times, so final value must be 2,000
    cout << "Final counter value: " << counter << endl;
    cout << "Expected counter value: 2000" << endl;

    return 0;
}
