#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    setbuf(stdout, NULL);
    pid_t value = fork();
    if (value < 0) {
        perror("fork");
        return 1;
    }
    if (value == 0) {
        printf("Child: fork() returned 0 (this identifies the child).\n");
        printf("Child PID = %ld, PPID = %ld\n", (long)getpid(), (long)getppid());
        return 0;
    }
    printf("Parent: fork() returned %ld (the PID of the new child).\n", (long)value);
    printf("Parent PID = %ld\n", (long)getpid());
    waitpid(value, NULL, 0);
    return 0;
}
