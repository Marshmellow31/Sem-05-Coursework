#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

using namespace std;

// Structure representing a bank account
struct Account {
    int id;               // Unique ID: 1 for A, 2 for B, 3 for C (used for lock ordering)
    char name;            // 'A', 'B', 'C'
    int balance;          // Current balance
    pthread_mutex_t lock; // Mutex to protect this account's balance
};

// Global bank accounts initialized to 1000 each
Account accA = {1, 'A', 1000, PTHREAD_MUTEX_INITIALIZER};
Account accB = {2, 'B', 1000, PTHREAD_MUTEX_INITIALIZER};
Account accC = {3, 'C', 1000, PTHREAD_MUTEX_INITIALIZER};

// Mutex for console printing (keeps log messages clean and readable)
pthread_mutex_t print_lock = PTHREAD_MUTEX_INITIALIZER;

// Safe money transfer function that prevents deadlock using LOCK ORDERING
void transferMoney(Account& from, Account& to, int amount, int transaction_num) {
    // --- DEADLOCK PREVENTION STRATEGY (Resource Hierarchy) ---
    // Problem: Thread 1 locks A->B, Thread 2 locks B->C, Thread 3 locks C->A.
    // If all threads lock their 'from' account simultaneously, a circular wait (deadlock) occurs.
    // Solution: Always acquire the lock with the lower account ID first!
    // This breaks circular wait and guarantees deadlock cannot happen.
    if (from.id < to.id) {
        pthread_mutex_lock(&from.lock);
        pthread_mutex_lock(&to.lock);
    } else {
        pthread_mutex_lock(&to.lock);
        pthread_mutex_lock(&from.lock);
    }

    // --- Critical Section: Modify Balances Atomically ---
    from.balance -= amount;
    to.balance += amount;

    // Print transaction details safely
    pthread_mutex_lock(&print_lock);
    cout << "Transferred " << amount << " from Account " << from.name
         << " to Account " << to.name
         << " (Tx #" << transaction_num << ")" << endl;
    pthread_mutex_unlock(&print_lock);

    // Release locks in reverse order
    if (from.id < to.id) {
        pthread_mutex_unlock(&to.lock);
        pthread_mutex_unlock(&from.lock);
    } else {
        pthread_mutex_unlock(&from.lock);
        pthread_mutex_unlock(&to.lock);
    }
}

// Thread 1: Transfers 100 from Account A to Account B, 5 times
void* thread1_func(void* arg) {
    for (int i = 1; i <= 5; i++) {
        transferMoney(accA, accB, 100, i);
        // Random latency (10ms to 40ms) to simulate real-world network delay
        usleep((10 + rand() % 30) * 1000);
    }
    return NULL;
}

// Thread 2: Transfers 200 from Account B to Account C, 5 times
void* thread2_func(void* arg) {
    for (int i = 1; i <= 5; i++) {
        transferMoney(accB, accC, 200, i);
        // Random latency (10ms to 40ms) to simulate real-world network delay
        usleep((10 + rand() % 30) * 1000);
    }
    return NULL;
}

// Thread 3: Transfers 150 from Account C to Account A, 5 times
void* thread3_func(void* arg) {
    for (int i = 1; i <= 5; i++) {
        transferMoney(accC, accA, 150, i);
        // Random latency (10ms to 40ms) to simulate real-world network delay
        usleep((10 + rand() % 30) * 1000);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t t1, t2, t3;

    cout << "=== Question 3: Multi-Account Banking Simulation ===" << endl;
    cout << "Initial Balances:" << endl;
    cout << "  Account A: " << accA.balance << endl;
    cout << "  Account B: " << accB.balance << endl;
    cout << "  Account C: " << accC.balance << endl;
    cout << "  Total: " << (accA.balance + accB.balance + accC.balance) << endl;
    cout << "\nStarting concurrent transfers...\n" << endl;

    // Create the 3 concurrent transfer threads
    pthread_create(&t1, NULL, thread1_func, NULL);
    pthread_create(&t2, NULL, thread2_func, NULL);
    pthread_create(&t3, NULL, thread3_func, NULL);

    // Wait for all 3 threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    // Print final balances
    cout << "\nAll transactions completed!" << endl;
    cout << "Final Balances:" << endl;
    cout << "  Account A: " << accA.balance << " (Expected: 1250)" << endl;
    cout << "  Account B: " << accB.balance << " (Expected: 500)" << endl;
    cout << "  Account C: " << accC.balance << " (Expected: 1250)" << endl;
    cout << "  Total Sum: " << (accA.balance + accB.balance + accC.balance) << " (Expected: 3000)" << endl;

    // Destroy mutex locks
    pthread_mutex_destroy(&accA.lock);
    pthread_mutex_destroy(&accB.lock);
    pthread_mutex_destroy(&accC.lock);
    pthread_mutex_destroy(&print_lock);

    return 0;
}
