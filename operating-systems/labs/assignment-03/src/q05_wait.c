#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    setbuf(stdout, NULL);
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        int sum = 0;
        for (int i = 1; i <= 10; ++i)
            sum += i;
        printf("Child: sum of 1 to 10 = %d\n", sum);
        return 0;
    }
    printf("Parent: waiting for child %ld...\n", (long)pid);
    waitpid(pid, NULL, 0);
    printf("Parent: child has completed; parent continues.\n");
    return 0;
}
