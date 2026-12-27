/* Question 2: Contiguous memory allocation
   Compile: gcc q2.c -o allocator
   Run:     ./allocator 1048576
   Commands: RQ P0 40000 W | RL P0 | STAT | X
   F = First Fit, B = Best Fit, W = Worst Fit
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

#define MAX_BLOCKS 1000
#define NAME_LENGTH 32

/* Each array entry describes one allocated or free memory region.
   The array always follows increasing memory addresses. */
struct Block {
    int start;
    int size;
    int is_free;
    char process[NAME_LENGTH];
};

struct Block blocks[MAX_BLOCKS];
int block_count = 1;

/* Convert a string to a positive int, rejecting invalid input. */
int read_positive_number(const char *text, int *number)
{
    char *end;
    long value;

    if (text[0] == '\0')
        return 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9')
            return 0;
    }

    errno = 0;
    value = strtol(text, &end, 10);
    if (errno == ERANGE || *end != '\0' || value <= 0 || value > INT_MAX)
        return 0;

    *number = (int)value;
    return 1;
}

void request_memory(const char *process, int size, char strategy)
{
    int chosen = -1;

    if (strlen(process) >= NAME_LENGTH) {
        printf("Process name must contain at most 31 characters.\n");
        return;
    }

    for (int i = 0; i < block_count; i++) {
        if (!blocks[i].is_free && strcmp(blocks[i].process, process) == 0) {
            printf("This process already has allocated memory.\n");
            return;
        }
    }

    /* Find a free block that is large enough. */
    for (int i = 0; i < block_count; i++) {
        if (!blocks[i].is_free || blocks[i].size < size)
            continue;

        if (chosen == -1)
            chosen = i;

        if (strategy == 'F')
            break;
        if (strategy == 'B' && blocks[i].size < blocks[chosen].size)
            chosen = i;
        if (strategy == 'W' && blocks[i].size > blocks[chosen].size)
            chosen = i;
    }

    if (chosen == -1) {
        printf("Request rejected: no large enough contiguous free block.\n");
        return;
    }

    /* Split the chosen block if some memory will remain unused. */
    if (blocks[chosen].size > size) {
        if (block_count == MAX_BLOCKS) {
            printf("Request rejected: the block table is full.\n");
            return;
        }

        /* Shift entries right to make room for the remaining free block. */
        for (int i = block_count; i > chosen + 1; i--)
            blocks[i] = blocks[i - 1];

        blocks[chosen + 1].start = blocks[chosen].start + size;
        blocks[chosen + 1].size = blocks[chosen].size - size;
        blocks[chosen + 1].is_free = 1;
        blocks[chosen + 1].process[0] = '\0';
        blocks[chosen].size = size;
        block_count++;
    }

    blocks[chosen].is_free = 0;
    strcpy(blocks[chosen].process, process);
}

void release_memory(const char *process)
{
    int found = -1;

    for (int i = 0; i < block_count; i++) {
        if (!blocks[i].is_free && strcmp(blocks[i].process, process) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Process not found.\n");
        return;
    }

    blocks[found].is_free = 1;
    blocks[found].process[0] = '\0';

    /* Merge adjacent free blocks. Recheck the same position after a merge. */
    for (int i = 0; i < block_count - 1; ) {
        if (blocks[i].is_free && blocks[i + 1].is_free) {
            blocks[i].size += blocks[i + 1].size;
            for (int j = i + 1; j < block_count - 1; j++)
                blocks[j] = blocks[j + 1];
            block_count--;
        } else {
            i++;
        }
    }
}

void show_status(void)
{
    for (int i = 0; i < block_count; i++) {
        int end = blocks[i].start + blocks[i].size - 1;

        printf("Addresses [%d:%d] ", blocks[i].start, end);
        if (blocks[i].is_free)
            printf("Unused\n");
        else
            printf("Process %s\n", blocks[i].process);
    }

}

int main(int argc, char *argv[])
{
    int total_memory;

    if (argc != 2 || !read_positive_number(argv[1], &total_memory)) {
        printf("Usage: %s <positive total memory up to %d>\n", argv[0], INT_MAX);
        return 1;
    }

    char line[256];
    char *words[5];

    blocks[0].start = 0;
    blocks[0].size = total_memory;
    blocks[0].is_free = 1;
    blocks[0].process[0] = '\0';

    while (1) {
        int word_count = 0;
        char *word;

        printf("allocator> ");
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        /* Discard an overlong command instead of executing only part of it. */
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Read the rest of this line. */
            }
            printf("Command is too long.\n");
            continue;
        }

        /* Split the command into words separated by spaces or tabs. */
        word = strtok(line, " \t\r\n");
        while (word != NULL && word_count < 5) {
            words[word_count++] = word;
            word = strtok(NULL, " \t\r\n");
        }

        if (word_count == 0)
            continue;

        if (strcmp(words[0], "RQ") == 0 && word_count == 4) {
            int size;
            char strategy = words[3][0];

            if (!read_positive_number(words[2], &size)) {
                printf("Size must be a positive integer up to %d.\n", INT_MAX);
                continue;
            }
            if (strlen(words[3]) != 1 ||
                (strategy != 'F' && strategy != 'B' && strategy != 'W')) {
                printf("Strategy must be F, B, or W.\n");
                continue;
            }
            request_memory(words[1], size, strategy);
        } else if (strcmp(words[0], "RL") == 0 && word_count == 2) {
            release_memory(words[1]);
        } else if (strcmp(words[0], "STAT") == 0 && word_count == 1) {
            show_status();

        } else if (strcmp(words[0], "X") == 0 && word_count == 1) {
            break;
        } else {
            printf("Commands: RQ <process> <size> <F|B|W>, RL <process>, STAT, X\n");
        }
    }

    return 0;
}
