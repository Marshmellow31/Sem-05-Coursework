#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    setbuf(stdout, NULL);
    pid_t first = fork();
    if (first < 0) {
        perror("fork");
        return 1;
    }
    if (first == 0) {
        printf("First child (PID %ld) executes pwd:\n", (long)getpid());
        execlp("pwd", "pwd", (char *)NULL);
        perror("execlp pwd");
        _exit(1);
    }

    pid_t second = fork();
    if (second < 0) {
        perror("fork");
        waitpid(first, NULL, 0);
        return 1;
    }
    if (second == 0) {
        printf("Second child (PID %ld) executes uname -s:\n", (long)getpid());
        execlp("uname", "uname", "-s", (char *)NULL);
        perror("execlp uname");
        _exit(1);
    }

    waitpid(first, NULL, 0);
    waitpid(second, NULL, 0);
    printf("Parent: both child processes have terminated.\n");
    return 0;
}
