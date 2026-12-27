#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const double *values;
    size_t count;
    double average;
    double minimum;
    double maximum;
} Statistics;

static void *find_average(void *argument) {
    Statistics *stats = argument;
    double sum = 0.0;
    for (size_t i = 0; i < stats->count; ++i)
        sum += stats->values[i];
    stats->average = sum / stats->count;
    return NULL;
}

static void *find_minimum(void *argument) {
    Statistics *stats = argument;
    stats->minimum = stats->values[0];
    for (size_t i = 1; i < stats->count; ++i)
        if (stats->values[i] < stats->minimum)
            stats->minimum = stats->values[i];
    return NULL;
}

static void *find_maximum(void *argument) {
    Statistics *stats = argument;
    stats->maximum = stats->values[0];
    for (size_t i = 1; i < stats->count; ++i)
        if (stats->values[i] > stats->maximum)
            stats->maximum = stats->values[i];
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <number1> [number2 ...]\n", argv[0]);
        return 1;
    }
    size_t count = (size_t)(argc - 1);
    double *values = malloc(count * sizeof(*values));
    if (!values) {
        perror("malloc");
        return 1;
    }
    for (size_t i = 0; i < count; ++i) {
        errno = 0;
        char *end = NULL;
        values[i] = strtod(argv[i + 1], &end);
        if (errno || *end != '\0') {
            fprintf(stderr, "Invalid number: %s\n", argv[i + 1]);
            free(values);
            return 1;
        }
    }

    Statistics stats = {values, count, 0.0, 0.0, 0.0};
    pthread_t threads[3];
    void *(*tasks[3])(void *) = {find_average, find_maximum, find_minimum};
    for (size_t i = 0; i < 3; ++i) {
        if (pthread_create(&threads[i], NULL, tasks[i], &stats) != 0) {
            fprintf(stderr, "Could not create thread.\n");
            for (size_t j = 0; j < i; ++j)
                pthread_join(threads[j], NULL);
            free(values);
            return 1;
        }
    }
    for (size_t i = 0; i < 3; ++i)
        pthread_join(threads[i], NULL);

    printf("Average = %.2f\nMaximum = %.2f\nMinimum = %.2f\n",
           stats.average, stats.maximum, stats.minimum);
    free(values);
    return 0;
}
