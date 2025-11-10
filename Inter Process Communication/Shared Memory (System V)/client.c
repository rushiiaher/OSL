#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    key_t key = ftok("shmfile", 65);
    int shmid = shmget(key, 1024, 0666);
    char *str = (char *) shmat(shmid, NULL, 0);

    printf("Message read from shared memory:\n%s\n", str);

    shmdt(str);
    shmctl(shmid, IPC_RMID, NULL); // destroy shared memory
    return 0;
}

/*
gcc server.c -o server
gcc client.c -o client
./server
./client

*/