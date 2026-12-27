#include <stdio.h>

void allocate(int blocks[], int m, int processes[], int n, int strategy)
{
    int remaining[100];
    const char *names[] = {"First-Fit", "Best-Fit", "Worst-Fit"};

    // Each strategy starts with the original free blocks.
    for (int j = 0; j < m; j++)
        remaining[j] = blocks[j];

    printf("\n%s\nProcess\tSize\tBlock\n", names[strategy]);
    for (int i = 0; i < n; i++) {
        int chosen = -1;
        for (int j = 0; j < m; j++) {
            if (remaining[j] < processes[i])
                continue;
            if (chosen == -1 ||
                (strategy == 1 && remaining[j] < remaining[chosen]) ||
                (strategy == 2 && remaining[j] > remaining[chosen]))
                chosen = j;
            if (strategy == 0)
                break;
        }

        if (chosen == -1)
            printf("P%d\t%d\tNot allocated\n", i + 1, processes[i]);
        else {
            printf("P%d\t%d\t%d\n", i + 1, processes[i], chosen + 1);
            remaining[chosen] -= processes[i];
        }
    }
    printf("Remaining free space in each block:\n");
    for (int j = 0; j < m; j++)
        printf("Block %d: %d\n", j + 1, remaining[j]);
}

int main(void)
{
    int blocks[100], processes[100], m, n;

    printf("Enter number of free blocks (1-100): ");
    if (scanf("%d", &m) != 1 || m < 1 || m > 100)
        return 1;
    printf("Enter free block sizes: ");
    for (int i = 0; i < m; i++) {
        if (scanf("%d", &blocks[i]) != 1 || blocks[i] <= 0)
            return 1;
    }
    printf("Enter number of processes (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
        return 1;
    printf("Enter process sizes: ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &processes[i]) != 1 || processes[i] <= 0)
            return 1;
    }

    // Split a free block on allocation; its remainder can be reused.
    for (int strategy = 0; strategy < 3; strategy++)
        allocate(blocks, m, processes, n, strategy);
    return 0;
}
