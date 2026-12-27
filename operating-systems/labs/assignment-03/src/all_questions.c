#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

typedef struct {
    size_t count;
    unsigned long long *values;
} FibonacciData;

typedef struct {
    const double *values;
    size_t count;
    double average;
    double minimum;
    double maximum;
} Statistics;

static long read_long(const char *prompt, long minimum, long maximum) {
    char line[128];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin))
            exit(1);
        errno = 0;
        char *end = NULL;
        long value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t')
            ++end;
        if (!errno && (*end == '\n' || *end == '\0') &&
            value >= minimum && value <= maximum)
            return value;
        printf("Enter a value from %ld to %ld.\n", minimum, maximum);
    }
}

static void question_1(void) {
    printf("Current Process ID (PID): %ld\n", (long)getpid());
    printf("Parent Process ID (PPID): %ld\n", (long)getppid());
}

static void question_2(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return; }
    if (pid == 0) {
        printf("Child process: PID = %ld, PPID = %ld\n",
               (long)getpid(), (long)getppid());
        _exit(0);
    }
    printf("Parent process: PID = %ld, PPID = %ld, child PID = %ld\n",
           (long)getpid(), (long)getppid(), (long)pid);
    waitpid(pid, NULL, 0);
}

static void question_3(void) {
    pid_t value = fork();
    if (value < 0) { perror("fork"); return; }
    if (value == 0) {
        printf("Child: fork() returned 0; PID = %ld, PPID = %ld.\n",
               (long)getpid(), (long)getppid());
        _exit(0);
    }
    printf("Parent: fork() returned %ld, the new child's PID.\n", (long)value);
    waitpid(value, NULL, 0);
}

static void question_4(void) {
    pid_t original = getpid();
    pid_t first = fork();
    if (first < 0) { perror("first fork"); return; }
    pid_t second = fork();
    if (second < 0) { perror("second fork"); _exit(1); }
    printf("Process PID = %ld, PPID = %ld\n", (long)getpid(), (long)getppid());
    if (second > 0)
        waitpid(second, NULL, 0);
    if (getpid() == original && first > 0)
        waitpid(first, NULL, 0);
    if (getpid() != original)
        _exit(0);
    printf("Two fork() calls created 2^2 = 4 total processes.\n");
}

static void question_5(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return; }
    if (pid == 0) {
        int sum = 0;
        for (int i = 1; i <= 10; ++i) sum += i;
        printf("Child: sum of 1 to 10 = %d\n", sum);
        _exit(0);
    }
    printf("Parent: waiting for child %ld...\n", (long)pid);
    waitpid(pid, NULL, 0);
    printf("Parent: child has completed; parent continues.\n");
}

static void question_6(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return; }
    if (pid == 0) {
        printf("Child: replacing process image with the date command.\n");
        execlp("date", "date", "+%A, %d %B %Y - %T", (char *)NULL);
        perror("execlp");
        _exit(1);
    }
    waitpid(pid, NULL, 0);
    printf("Parent: child command finished.\n");
}

static void question_7(void) {
    pid_t first = fork();
    if (first < 0) { perror("fork"); return; }
    if (first == 0) {
        printf("First child (PID %ld) executes pwd:\n", (long)getpid());
        execlp("pwd", "pwd", (char *)NULL);
        perror("execlp pwd");
        _exit(1);
    }
    pid_t second = fork();
    if (second < 0) { perror("fork"); waitpid(first, NULL, 0); return; }
    if (second == 0) {
        printf("Second child (PID %ld) executes uname -s:\n", (long)getpid());
        execlp("uname", "uname", "-s", (char *)NULL);
        perror("execlp uname");
        _exit(1);
    }
    waitpid(first, NULL, 0);
    waitpid(second, NULL, 0);
    printf("Parent: both child processes have terminated.\n");
}

static void question_8(void) {
    printf("Parent (PID %ld): before creating the child.\n", (long)getpid());
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return; }
    if (pid == 0) {
        printf("Child: PID = %ld; now replacing itself using exec().\n", (long)getpid());
        execlp("echo", "echo", "Child: external command is running.", (char *)NULL);
        perror("execlp");
        _exit(1);
    }
    printf("Parent: waiting while child %ld executes.\n", (long)pid);
    waitpid(pid, NULL, 0);
    printf("Parent: after the child's execution.\n");
}

static void *generate_fibonacci(void *argument) {
    FibonacciData *data = argument;
    if (data->count > 0) data->values[0] = 0;
    if (data->count > 1) data->values[1] = 1;
    for (size_t i = 2; i < data->count; ++i)
        data->values[i] = data->values[i - 1] + data->values[i - 2];
    return NULL;
}

static void question_9(void) {
    long count = read_long("Number of Fibonacci terms (1-93): ", 1, 93);
    FibonacciData data = {(size_t)count, calloc((size_t)count, sizeof(*data.values))};
    if (!data.values) { perror("calloc"); return; }
    pthread_t worker;
    if (pthread_create(&worker, NULL, generate_fibonacci, &data) != 0) {
        fprintf(stderr, "Could not create thread.\n");
        free(data.values);
        return;
    }
    pthread_join(worker, NULL);
    printf("Fibonacci sequence: ");
    for (size_t i = 0; i < data.count; ++i)
        printf("%llu%s", data.values[i], i + 1 == data.count ? "\n" : " ");
    free(data.values);
}

static int is_prime(long number) {
    if (number < 2) return 0;
    for (long divisor = 2; divisor <= number / divisor; ++divisor)
        if (number % divisor == 0) return 0;
    return 1;
}

static void *print_primes(void *argument) {
    long limit = *(long *)argument;
    printf("Prime numbers up to %ld: ", limit);
    for (long number = 2; number <= limit; ++number)
        if (is_prime(number)) printf("%ld ", number);
    putchar('\n');
    return NULL;
}

static void question_10(void) {
    long limit = read_long("Find primes up to (2-1000000): ", 2, 1000000);
    pthread_t worker;
    if (pthread_create(&worker, NULL, print_primes, &limit) != 0) {
        fprintf(stderr, "Could not create thread.\n");
        return;
    }
    pthread_join(worker, NULL);
}

static void *find_average(void *argument) {
    Statistics *stats = argument;
    double sum = 0.0;
    for (size_t i = 0; i < stats->count; ++i) sum += stats->values[i];
    stats->average = sum / stats->count;
    return NULL;
}

static void *find_minimum(void *argument) {
    Statistics *stats = argument;
    stats->minimum = stats->values[0];
    for (size_t i = 1; i < stats->count; ++i)
        if (stats->values[i] < stats->minimum) stats->minimum = stats->values[i];
    return NULL;
}

static void *find_maximum(void *argument) {
    Statistics *stats = argument;
    stats->maximum = stats->values[0];
    for (size_t i = 1; i < stats->count; ++i)
        if (stats->values[i] > stats->maximum) stats->maximum = stats->values[i];
    return NULL;
}

static void question_11(void) {
    long count = read_long("How many numbers (1-100): ", 1, 100);
    double *values = malloc((size_t)count * sizeof(*values));
    if (!values) { perror("malloc"); return; }
    char line[128];
    for (long i = 0; i < count; ++i) {
        for (;;) {
            printf("Number %ld: ", i + 1);
            if (!fgets(line, sizeof(line), stdin)) { free(values); exit(1); }
            char *end = NULL;
            errno = 0;
            values[i] = strtod(line, &end);
            while (*end == ' ' || *end == '\t') ++end;
            if (!errno && (*end == '\n' || *end == '\0')) break;
            puts("Enter a valid number.");
        }
    }
    Statistics stats = {values, (size_t)count, 0.0, 0.0, 0.0};
    pthread_t threads[3];
    void *(*tasks[3])(void *) = {find_average, find_maximum, find_minimum};
    size_t created = 0;
    for (; created < 3; ++created)
        if (pthread_create(&threads[created], NULL, tasks[created], &stats) != 0)
            break;
    for (size_t i = 0; i < created; ++i) pthread_join(threads[i], NULL);
    if (created == 3)
        printf("Average = %.2f\nMaximum = %.2f\nMinimum = %.2f\n",
               stats.average, stats.maximum, stats.minimum);
    else
        fprintf(stderr, "Could not create all worker threads.\n");
    free(values);
}

int main(void) {
    setbuf(stdout, NULL);
    puts("\nCS 363 Assignment 3 - Process and Threads");
    puts("1. Display PID and PPID");
    puts("2. Create parent and child process");
    puts("3. Demonstrate fork() return value");
    puts("4. Demonstrate multiple fork() calls");
    puts("5. Parent waits for child");
    puts("6. Child executes an external command");
    puts("7. Two children execute different commands");
    puts("8. Parent-child relationship with exec()");
    puts("9. Fibonacci sequence using a thread");
    puts("10. Prime numbers using a thread");
    puts("11. Statistics using three threads");
    long choice = read_long("Select a question number (1-11): ", 1, 11);
    putchar('\n');

    void (*questions[])(void) = {
        question_1, question_2, question_3, question_4, question_5,
        question_6, question_7, question_8, question_9, question_10,
        question_11
    };
    questions[choice - 1]();
    return 0;
}
