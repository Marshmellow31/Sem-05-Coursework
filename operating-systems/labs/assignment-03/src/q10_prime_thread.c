#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static int is_prime(long number) {
    if (number < 2)
        return 0;
    for (long divisor = 2; divisor <= number / divisor; ++divisor)
        if (number % divisor == 0)
            return 0;
    return 1;
}

static void *print_primes(void *argument) {
    long limit = *(long *)argument;
    printf("Prime numbers up to %ld: ", limit);
    for (long number = 2; number <= limit; ++number)
        if (is_prime(number))
            printf("%ld ", number);
    putchar('\n');
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <positive integer>\n", argv[0]);
        return 1;
    }
    errno = 0;
    char *end = NULL;
    long limit = strtol(argv[1], &end, 10);
    if (errno || *end != '\0' || limit < 2) {
        fprintf(stderr, "Please enter an integer greater than or equal to 2.\n");
        return 1;
    }
    pthread_t worker;
    if (pthread_create(&worker, NULL, print_primes, &limit) != 0) {
        fprintf(stderr, "Could not create thread.\n");
        return 1;
    }
    pthread_join(worker, NULL);
    return 0;
}
