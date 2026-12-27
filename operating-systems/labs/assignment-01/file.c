#include <stdio.h>

int main() {
    FILE *fp;

    fp = fopen("info.txt", "w");

    if (fp == NULL) {
        printf("Error creating file.\n");
        return 1;
    }

    fprintf(fp, "Name: Example Student\n");
    fprintf(fp, "Roll Number: 000000000\n");
    fprintf(fp, "Course: B.Tech CSE\n");

    fclose(fp);

    printf("Information stored successfully in info.txt\n");

    return 0;
}
