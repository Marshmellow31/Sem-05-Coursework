#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("Current Process ID (PID): %ld\n", (long)getpid());
    printf("Parent Process ID (PPID): %ld\n", (long)getppid());
    return 0;
}
