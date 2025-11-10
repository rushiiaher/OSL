#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

int main() {
    char sentence[200];
    int fd1, fd2;

    mkfifo("fifo1", 0666);
    mkfifo("fifo2", 0666);

    fd1 = open("fifo1", O_RDONLY);
    read(fd1, sentence, sizeof(sentence));
    close(fd1);

    int chars = 0, words = 0, lines = 0;
    for (int i = 0; sentence[i] != '\0'; i++) {
        chars++;
        if (sentence[i] == ' ' || sentence[i] == '\n' || sentence[i+1] == '\0')
            words++;
        if (sentence[i] == '\n')
            lines++;
    }
    if (lines == 0) lines = 1; // at least one line

    FILE *f = fopen("output.txt", "w");
    fprintf(f, "Characters: %d\nWords: %d\nLines: %d\n", chars, words, lines);
    fclose(f);

    char result[200];
    FILE *fp = fopen("output.txt", "r");
    fread(result, sizeof(char), sizeof(result), fp);
    fclose(fp);

    fd2 = open("fifo2", O_WRONLY);
    write(fd2, result, sizeof(result));
    close(fd2);

    return 0;
}


/*
gcc process1.c -o p1
gcc process2.c -o p2
./p2 &       # Run process 2 in background
./p1         # Run process 1 (enter sentence)

*/