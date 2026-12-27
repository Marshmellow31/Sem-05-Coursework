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
        printf("Child process: PID = %ld, PPID = %ld\n",
               (long)getpid(), (long)getppid());
        return 0;
    }
    printf("Parent process: PID = %ld, PPID = %ld, child PID = %ld\n",
           (long)getpid(), (long)getppid(), (long)pid);
    waitpid(pid, NULL, 0);
    return 0;
}
