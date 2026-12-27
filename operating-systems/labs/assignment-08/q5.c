#include <stdio.h>

int main(void)
{
    int blocks[100], processes[100], used[100] = {0}, holes[100];
    int m, n;
    long long internal = 0, free_partitions = 0, total_free = 0;
    int largest = 0;

    printf("Enter number of memory blocks (1-100): ");
    if (scanf("%d", &m) != 1 || m < 1 || m > 100)
        return 1;
    printf("Enter block sizes: ");
    for (int j = 0; j < m; j++) {
        if (scanf("%d", &blocks[j]) != 1 || blocks[j] <= 0)
            return 1;
        holes[j] = blocks[j];
    }
    printf("Enter number of processes (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
        return 1;
    printf("Enter process sizes: ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &processes[i]) != 1 || processes[i] <= 0)
            return 1;
    }

    // Fixed partitions: one process occupies a whole partition.
    printf("\nINTERNAL FRAGMENTATION (fixed partitions, First-Fit)\n");
    for (int i = 0; i < n; i++) {
        int chosen = -1;
        for (int j = 0; j < m; j++) {
            if (!used[j] && blocks[j] >= processes[i]) {
                chosen = j;
                break;
            }
        }
        if (chosen == -1)
            printf("P%d: not allocated\n", i + 1);
        else {
            used[chosen] = 1;
            internal += blocks[chosen] - processes[i];
            printf("P%d -> partition %d; unused inside = %d\n",
                   i + 1, chosen + 1, blocks[chosen] - processes[i]);
        }
    }
    for (int j = 0; j < m; j++) {
        if (!used[j])
            free_partitions += blocks[j];
    }
    printf("Internal fragmentation = %lld\n", internal);
    printf("Free unallocated partitions = %lld\n", free_partitions);
    printf("Total unused memory = %lld\n", internal + free_partitions);

    // Separate scenario: variable allocation splits free holes exactly.
    // Input blocks represent separate holes with occupied memory between them.
    printf("\nEXTERNAL FRAGMENTATION (separate holes, First-Fit)\n");
    for (int i = 0; i < n; i++) {
        int chosen = -1;
        long long available = 0;
        for (int j = 0; j < m; j++) {
            available += holes[j];
            if (chosen == -1 && holes[j] >= processes[i])
                chosen = j;
        }
        if (chosen != -1) {
            holes[chosen] -= processes[i];
            printf("P%d -> hole %d\n", i + 1, chosen + 1);
        } else if (available >= processes[i]) {
            printf("P%d: external fragmentation; %lld free in total, "
                   "but no single hole fits %d\n", i + 1, available, processes[i]);
        } else {
            printf("P%d: insufficient total free memory\n", i + 1);
        }
    }
    for (int j = 0; j < m; j++) {
        printf("Hole %d remaining: %d\n", j + 1, holes[j]);
        total_free += holes[j];
        if (holes[j] > largest)
            largest = holes[j];
    }
    printf("Total unused memory in free holes = %lld\n", total_free);
    printf("Largest contiguous free hole = %d\n", largest);
    printf("Free memory outside the largest hole = %lld\n", total_free - largest);
    printf("External fragmentation depends on the requested process size.\n");
    return 0;
}
