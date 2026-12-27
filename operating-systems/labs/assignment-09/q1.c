/* Question 1: Virtual address translation
   Compile: gcc q1.c -o addresses
   Run:     ./addresses 19986
*/

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <errno.h>

#define PAGE_SIZE 4096

int main(int argc, char *argv[])
{
    unsigned long long input;
    uint32_t address, page_number, offset;
    char *end;

    if (argc != 2) {
        printf("Usage: %s <decimal virtual address>\n", argv[0]);
        return 1;
    }

    /* Accept only decimal digits, without a sign or spaces. */
    if (argv[1][0] == '\0') {
        printf("Invalid address.\n");
        return 1;
    }
    for (int i = 0; argv[1][i] != '\0'; i++) {
        if (argv[1][i] < '0' || argv[1][i] > '9') {
            printf("Enter a decimal address from 0 to 4294967295.\n");
            return 1;
        }
    }

    errno = 0;
    input = strtoull(argv[1], &end, 10);
    if (errno == ERANGE || *end != '\0' || input > UINT32_MAX) {
        printf("Enter a decimal address from 0 to 4294967295.\n");
        return 1;
    }

    address = (uint32_t)input;
    page_number = address / PAGE_SIZE;
    offset = address % PAGE_SIZE;

    printf("The address %" PRIu32 " contains:\n", address);
    printf("page number = %" PRIu32 "\n", page_number);
    printf("offset = %" PRIu32 "\n", offset);
    return 0;
}
