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
        printf("Child: replacing process image with the date command.\n");
        execlp("date", "date", "+%A, %d %B %Y - %T", (char *)NULL);
        perror("execlp");
        _exit(1);
    }
    waitpid(pid, NULL, 0);
    printf("Parent: child command finished.\n");
    return 0;
}
