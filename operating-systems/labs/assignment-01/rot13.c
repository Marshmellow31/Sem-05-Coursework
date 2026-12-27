#include <stdio.h>

static int rotate_character(int ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 'a' + (ch - 'a' + 13) % 26;
    }

    if (ch >= 'A' && ch <= 'Z') {
        return 'A' + (ch - 'A' + 13) % 26;
    }

    return ch;
}

int main(void) {
    const char *input_name = "filtered.txt";
    const char *output_name = "rot13.txt";
    FILE *input;
    FILE *output;
    int ch;

    input = fopen(input_name, "r");
    if (input == NULL) {
        perror("Could not open filtered.txt");
        return 1;
    }

    output = fopen(output_name, "w");
    if (output == NULL) {
        perror("Could not create rot13.txt");
        fclose(input);
        return 1;
    }

    while ((ch = fgetc(input)) != EOF) {
        if (fputc(rotate_character(ch), output) == EOF) {
            fprintf(stderr, "Could not write to %s.\n", output_name);
            fclose(input);
            fclose(output);
            return 1;
        }
    }

    if (ferror(input)) {
        fprintf(stderr, "Could not read %s.\n", input_name);
        fclose(input);
        fclose(output);
        return 1;
    }

    fclose(input);

    if (fclose(output) == EOF) {
        perror("Could not finish writing rot13.txt");
        return 1;
    }

    printf("ROT13 output written to %s\n", output_name);
    return 0;
}
