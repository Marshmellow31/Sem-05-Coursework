#include <stdio.h>

int main(void)
{
    int table[100];
    int memory, page_size, process_size, pages, frames, logical;

    printf("Enter physical memory size, page size, and process size (bytes): ");
    if (scanf("%d %d %d", &memory, &page_size, &process_size) != 3 ||
        memory <= 0 || page_size <= 0 || process_size <= 0) {
        printf("Sizes must be positive.\n");
        return 1;
    }

    frames = memory / page_size;
    pages = process_size / page_size + (process_size % page_size != 0);
    if (pages > 100 || pages > frames) {
        printf("Not enough frames, or process needs more than 100 pages.\n");
        return 1;
    }

    printf("Frames available: %d; pages needed: %d\n", frames, pages);
    printf("Frame numbers start at 0.\n");
    for (int i = 0; i < pages; i++) {
        printf("Enter frame number for page %d: ", i);
        if (scanf("%d", &table[i]) != 1 || table[i] < 0 || table[i] >= frames) {
            printf("Invalid frame number.\n");
            return 1;
        }
        for (int j = 0; j < i; j++) {
            if (table[j] == table[i]) {
                printf("Frame already assigned to another page.\n");
                return 1;
            }
        }
    }

    printf("\nPage\tFrame\n");
    for (int i = 0; i < pages; i++)
        printf("%d\t%d\n", i, table[i]);

    while (1) {
        printf("\nEnter logical address (-1 to exit): ");
        if (scanf("%d", &logical) != 1)
            return 1;
        if (logical == -1)
            break;
        if (logical < 0 || logical >= process_size) {
            printf("Address error: outside the process.\n");
            continue;
        }
        int page = logical / page_size;
        int offset = logical % page_size;
        int physical = table[page] * page_size + offset;
        printf("Page = %d, offset = %d, frame = %d\n", page, offset, table[page]);
        printf("Physical address = %d\n", physical);
    }
    return 0;
}
