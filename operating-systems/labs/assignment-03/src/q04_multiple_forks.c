#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    setbuf(stdout, NULL);
    pid_t original = getpid();
    pid_t first = fork();
    if (first < 0) {
        perror("first fork");
        return 1;
    }
    pid_t second = fork();
    if (second < 0) {
        perror("second fork");
        return 1;
    }

    printf("Process PID = %ld, PPID = %ld\n", (long)getpid(), (long)getppid());
    if (second > 0)
        waitpid(second, NULL, 0);
    if (getpid() == original && first > 0)
        waitpid(first, NULL, 0);
    if (getpid() == original)
        printf("Two fork() calls created 2^2 = 4 total processes.\n");
    return 0;
}
