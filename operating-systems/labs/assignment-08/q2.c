#include <stdio.h>
#include <limits.h>

int main(void)
{
    int base[100], limit[100];
    int n, process, logical;

    printf("Enter number of processes (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
        return 1;

    for (int i = 0; i < n; i++) {
        printf("P%d: enter base address and size: ", i + 1);
        if (scanf("%d %d", &base[i], &limit[i]) != 2 ||
            base[i] < 0 || limit[i] <= 0 || base[i] > INT_MAX - limit[i]) {
            printf("Invalid memory region.\n");
            return 1;
        }
        for (int j = 0; j < i; j++) {
            if (base[i] < base[j] + limit[j] &&
                base[j] < base[i] + limit[i]) {
                printf("Error: process memory regions overlap.\n");
                return 1;
            }
        }
    }

    printf("\nProcess\tBase\tLimit (size)\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\n", i + 1, base[i], limit[i]);

    // Selecting a process simulates loading its base and limit registers.
    while (1) {
        printf("\nEnter process number (0 to exit): ");
        if (scanf("%d", &process) != 1)
            return 1;
        if (process == 0)
            break;
        if (process < 1 || process > n) {
            printf("Invalid process number.\n");
            continue;
        }
        printf("Enter logical address: ");
        if (scanf("%d", &logical) != 1)
            return 1;

        int i = process - 1;
        if (logical < 0 || logical >= limit[i])
            printf("Protection fault: access denied for P%d.\n", process);
        else
            printf("Access allowed. Physical address = %d\n", base[i] + logical);
    }
    return 0;
}
