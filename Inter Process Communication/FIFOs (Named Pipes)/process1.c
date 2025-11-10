#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    char sentence[200], result[200];
    int fd1, fd2;

    mkfifo("fifo1", 0666);
    mkfifo("fifo2", 0666);

    printf("Enter a sentence:\n");
    fgets(sentence, sizeof(sentence), stdin);

    fd1 = open("fifo1", O_WRONLY);
    write(fd1, sentence, sizeof(sentence));
    close(fd1);

    fd2 = open("fifo2", O_RDONLY);
    read(fd2, result, sizeof(result));
    printf("\nResult from Process 2:\n%s\n", result);
    close(fd2);

    return 0;
}
