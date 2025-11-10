#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main() {
    key_t key = ftok("shmfile", 65); // unique key
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    char *str = (char *) shmat(shmid, NULL, 0);

    printf("Enter message for client: ");
    fgets(str, 1024, stdin);

    printf("Message written to shared memory.\n");

    shmdt(str);
    return 0;
}
