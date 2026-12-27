#include <stdio.h>
#include <string.h>

static int copy_file(FILE *source, FILE *destination) {
    int ch;

    while ((ch = fgetc(source)) != EOF) {
        if (fputc(ch, destination) == EOF) {
            return 0;
        }
    }

    return !ferror(source);
}

int main(void) {
    char first_name[256];
    char second_name[256];
    char output_name[256];
    FILE *first;
    FILE *second;
    FILE *output;

    printf("Enter the first file name: ");
    if (scanf("%255s", first_name) != 1) {
        fprintf(stderr, "Invalid file name.\n");
        return 1;
    }

    printf("Enter the second file name: ");
    if (scanf("%255s", second_name) != 1) {
        fprintf(stderr, "Invalid file name.\n");
        return 1;
    }

    printf("Enter the output file name: ");
    if (scanf("%255s", output_name) != 1) {
        fprintf(stderr, "Invalid file name.\n");
        return 1;
    }

    if (strcmp(output_name, first_name) == 0 ||
        strcmp(output_name, second_name) == 0) {
        fprintf(stderr, "The output file must be different from both input files.\n");
        return 1;
    }

    first = fopen(first_name, "rb");
    if (first == NULL) {
        perror("Could not open the first file");
        return 1;
    }

    second = fopen(second_name, "rb");
    if (second == NULL) {
        perror("Could not open the second file");
        fclose(first);
        return 1;
    }

    output = fopen(output_name, "wb");
    if (output == NULL) {
        perror("Could not create the output file");
        fclose(first);
        fclose(second);
        return 1;
    }

    if (!copy_file(first, output) || !copy_file(second, output)) {
        fprintf(stderr, "An error occurred while merging the files.\n");
        fclose(first);
        fclose(second);
        fclose(output);
        return 1;
    }

    fclose(first);
    fclose(second);

    if (fclose(output) == EOF) {
        perror("Could not finish writing the output file");
        return 1;
    }

    printf("Files merged successfully into %s\n", output_name);
    return 0;
}
