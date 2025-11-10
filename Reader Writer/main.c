/*
reader_writer.c
Demonstrates:
 - Thread synchronization using mutexes
 - Reader-Writer problem with Reader Priority

Compile:
    gcc -pthread reader_writer.c -o reader_writer
Run:
    ./reader_writer
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t mutex;     // For mutual exclusion on read_count
pthread_mutex_t wrt;       // For writer lock
int read_count = 0;        // Number of active readers
int shared_data = 0;       // Shared resource (e.g., file/database)

void *reader(void *arg) {
    int id = *((int *)arg);
    free(arg);

    while (1) {
        // Entry Section
        pthread_mutex_lock(&mutex);
        read_count++;
        if (read_count == 1)
            pthread_mutex_lock(&wrt); // first reader locks writer
        pthread_mutex_unlock(&mutex);

        // Critical Section (Reading)
        printf("📖 Reader %d: reading shared_data = %d\n", id, shared_data);
        usleep(150000); // simulate read time

        // Exit Section
        pthread_mutex_lock(&mutex);
        read_count--;
        if (read_count == 0)
            pthread_mutex_unlock(&wrt); // last reader unlocks writer
        pthread_mutex_unlock(&mutex);

        usleep(200000 + rand() % 300000); // wait before next read
    }
    return NULL;
}

void *writer(void *arg) {
    int id = *((int *)arg);
    free(arg);

    while (1) {
        pthread_mutex_lock(&wrt); // wait for access

        // Critical Section (Writing)
        shared_data++;
        printf("✍️  Writer %d: writing shared_data = %d\n", id, shared_data);
        usleep(250000); // simulate write time

        pthread_mutex_unlock(&wrt); // release lock

        usleep(400000 + rand() % 300000); // wait before next write
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int num_readers, num_writers;
    printf("Enter number of readers: ");
    scanf("%d", &num_readers);
    printf("Enter number of writers: ");
    scanf("%d", &num_writers);

    pthread_t rtid[num_readers], wtid[num_writers];

    pthread_mutex_init(&mutex, NULL);
    pthread_mutex_init(&wrt, NULL);

    // Create reader threads
    for (int i = 0; i < num_readers; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&rtid[i], NULL, reader, id);
    }

    // Create writer threads
    for (int i = 0; i < num_writers; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&wtid[i], NULL, writer, id);
    }

    // Join threads (never actually ends in this demo)
    for (int i = 0; i < num_readers; i++)
        pthread_join(rtid[i], NULL);
    for (int i = 0; i < num_writers; i++)
        pthread_join(wtid[i], NULL);

    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&wrt);

    return 0;
}
