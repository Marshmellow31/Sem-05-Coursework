#include <iostream>
#include <pthread.h>

using namespace std;

// Shared counter tracking the current number to print
int current_num = 1;
const int MAX_NUM = 20;

// Mutex and Condition Variable for coordinating threads
pthread_mutex_t lock_seq;
pthread_cond_t cond_seq;

// Thread 1: Prints only ODD numbers (1, 3, 5, ..., 19)
void* printOdd(void* arg) {
    while (true) {
        // 1. Lock mutex before checking shared state
        pthread_mutex_lock(&lock_seq);

        // 2. While it is NOT an odd number's turn, wait on condition variable.
        // Using while-loop avoids busy-waiting and handles spurious wakeups.
        while (current_num % 2 == 0 && current_num <= MAX_NUM) {
            pthread_cond_wait(&cond_seq, &lock_seq);
        }

        // 3. If numbers exceeded MAX_NUM, wake up the other thread and exit loop
        if (current_num > MAX_NUM) {
            pthread_cond_broadcast(&cond_seq);
            pthread_mutex_unlock(&lock_seq);
            break;
        }

        // 4. Print the odd number formatted with comma
        if (current_num > 1) {
            cout << ", ";
        }
        cout << current_num;
        cout.flush();

        // 5. Move to the next number
        current_num++;

        // 6. Signal the even thread to wake up
        pthread_cond_signal(&cond_seq);

        // 7. Unlock mutex
        pthread_mutex_unlock(&lock_seq);
    }
    return NULL;
}

// Thread 2: Prints only EVEN numbers (2, 4, 6, ..., 20)
void* printEven(void* arg) {
    while (true) {
        // 1. Lock mutex before checking shared state
        pthread_mutex_lock(&lock_seq);

        // 2. While it is NOT an even number's turn, wait on condition variable.
        while (current_num % 2 != 0 && current_num <= MAX_NUM) {
            pthread_cond_wait(&cond_seq, &lock_seq);
        }

        // 3. If numbers exceeded MAX_NUM, wake up the other thread and exit loop
        if (current_num > MAX_NUM) {
            pthread_cond_broadcast(&cond_seq);
            pthread_mutex_unlock(&lock_seq);
            break;
        }

        // 4. Print the even number
        cout << ", " << current_num;
        cout.flush();

        // 5. Move to the next number
        current_num++;

        // 6. Signal the odd thread to wake up
        pthread_cond_signal(&cond_seq);

        // 7. Unlock mutex
        pthread_mutex_unlock(&lock_seq);
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;

    cout << "=== Question 2: Alternating Sequence Generator (1 to 20) ===" << endl;
    cout << "Sequence: ";

    // Initialize mutex and condition variable
    pthread_mutex_init(&lock_seq, NULL);
    pthread_cond_init(&cond_seq, NULL);

    // Create Thread 1 (Odd) and Thread 2 (Even)
    pthread_create(&thread1, NULL, printOdd, NULL);
    pthread_create(&thread2, NULL, printEven, NULL);

    // Wait for both threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    cout << endl; // Move to next line

    // Destroy mutex and condition variable
    pthread_mutex_destroy(&lock_seq);
    pthread_cond_destroy(&cond_seq);

    return 0;
}
