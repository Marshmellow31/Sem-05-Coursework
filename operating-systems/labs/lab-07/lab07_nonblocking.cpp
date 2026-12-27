#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

#define MAX_RESOURCES 5

int available_resources = MAX_RESOURCES;
sem_t mutex_lock;

/*
 * Non-blocking decrease_count:
 * Returns 0 on success, or -1 if insufficient resources.
 */
int decrease_count(int count) {
    sem_wait(&mutex_lock);

    if (available_resources < count) {
        sem_post(&mutex_lock);
        return -1;
    } else {
        available_resources -= count;
        sem_post(&mutex_lock);
        return 0;
    }
}

/*
 * increase_count:
 * Increases available_resources by count.
 */
int increase_count(int count) {
    sem_wait(&mutex_lock);
    available_resources += count;
    sem_post(&mutex_lock);
    return 0;
}

void* process_function(void* arg) {
    int id = *(int*)arg;
    int count = 3;

    cout << "Process " << id << " attempting to get " << count << " resources..." << endl;

    if (decrease_count(count) == 0) {
        cout << "Process " << id << " got " << count << " resources! Working..." << endl;
        sleep(1);
        increase_count(count);
        cout << "Process " << id << " returned " << count << " resources." << endl;
    } else {
        cout << "Process " << id << " could NOT get " << count << " resources (request denied)." << endl;
    }

    return NULL;
}

int main() {
    pthread_t t1, t2, t3;
    int id1 = 1, id2 = 2, id3 = 3;

    sem_init(&mutex_lock, 0, 1);

    cout << "=== Non-Blocking Resource Management ===" << endl;
    cout << "Initial resources: " << available_resources << "\n" << endl;

    pthread_create(&t1, NULL, process_function, &id1);
    pthread_create(&t2, NULL, process_function, &id2);
    pthread_create(&t3, NULL, process_function, &id3);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    sem_destroy(&mutex_lock);

    cout << "\nFinal resources: " << available_resources << endl;
    return 0;
}
