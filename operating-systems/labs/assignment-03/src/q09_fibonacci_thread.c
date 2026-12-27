#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t count;
    unsigned long long *values;
} FibonacciData;

static void *generate_fibonacci(void *argument) {
    FibonacciData *data = argument;
    if (data->count > 0)
        data->values[0] = 0;
    if (data->count > 1)
        data->values[1] = 1;
    for (size_t i = 2; i < data->count; ++i)
        data->values[i] = data->values[i - 1] + data->values[i - 2];
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number of terms (1-93)>\n", argv[0]);
        return 1;
    }
    errno = 0;
    char *end = NULL;
    long count = strtol(argv[1], &end, 10);
    if (errno || *end != '\0' || count < 1 || count > 93) {
        fprintf(stderr, "Please enter an integer from 1 to 93.\n");
        return 1;
    }

    FibonacciData data = {(size_t)count, calloc((size_t)count, sizeof(*data.values))};
    if (!data.values) {
        perror("calloc");
        return 1;
    }
    pthread_t worker;
    if (pthread_create(&worker, NULL, generate_fibonacci, &data) != 0) {
        fprintf(stderr, "Could not create thread.\n");
        free(data.values);
        return 1;
    }
    pthread_join(worker, NULL);
    printf("Fibonacci sequence (%ld terms): ", count);
    for (size_t i = 0; i < data.count; ++i)
        printf("%llu%s", data.values[i], i + 1 == data.count ? "\n" : " ");
    free(data.values);
    return 0;
}
