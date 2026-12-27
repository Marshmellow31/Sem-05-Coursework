#include <ctype.h>
#include <stdio.h>

int main(void) {
    const char *output_name = "filtered.txt";
    FILE *output;
    int ch;
    unsigned long non_alphabetic_count = 0;

    output = fopen(output_name, "w");
    if (output == NULL) {
        perror("Could not create filtered.txt");
        return 1;
    }

    printf("Enter text, then press Ctrl+D (Ctrl+Z followed by Enter on Windows) to finish:\n");

    while ((ch = getchar()) != EOF) {
        unsigned char current = (unsigned char)ch;

        if (!isalpha(current)) {
            non_alphabetic_count++;
        }

        if (isalnum(current) && fputc(ch, output) == EOF) {
            fprintf(stderr, "Could not write to %s.\n", output_name);
            fclose(output);
            return 1;
        }
    }

    if (ferror(stdin)) {
        fprintf(stderr, "Could not read the input.\n");
        fclose(output);
        return 1;
    }

    if (fclose(output) == EOF) {
        perror("Could not finish writing filtered.txt");
        return 1;
    }

    printf("Number of non-alphabetic characters = %lu\n", non_alphabetic_count);
    printf("Alphanumeric characters written to %s\n", output_name);
    return 0;
}
