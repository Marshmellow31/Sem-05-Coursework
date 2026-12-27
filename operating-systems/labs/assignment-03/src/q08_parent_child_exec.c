#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    setbuf(stdout, NULL);
    printf("Parent (PID %ld): before creating the child.\n", (long)getpid());
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        printf("Child: PID = %ld; now replacing itself using exec().\n", (long)getpid());
        execlp("echo", "echo", "Child: external command is running.", (char *)NULL);
        perror("execlp");
        _exit(1);
    }
    printf("Parent: waiting while child %ld executes.\n", (long)pid);
    waitpid(pid, NULL, 0);
    printf("Parent: after the child's execution.\n");
    return 0;
}
