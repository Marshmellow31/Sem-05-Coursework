#include <stdio.h>
#include <limits.h>

int main(void)
{
    int base, limit, logical;

    printf("Enter base address and process size: ");
    if (scanf("%d %d", &base, &limit) != 2 || base < 0 ||
        limit <= 0 || base > INT_MAX - limit) {
        printf("Invalid base address or process size.\n");
        return 1;
    }

    printf("Enter logical address (offset from process start): ");
    if (scanf("%d", &logical) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    // The limit is the size, so valid offsets are 0 to limit - 1.
    if (logical < 0 || logical >= limit)
        printf("Address error: logical address is outside the process.\n");
    else
        printf("Physical address = %d + %d = %d\n",
               base, logical, base + logical);

    return 0;
}
