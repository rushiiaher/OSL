/*
 producer_consumer.c
 Demonstrates Producer-Consumer using:
   - counting semaphores: 'empty' and 'full'
   - mutex: to protect buffer access
   - poison-pill termination so consumers exit cleanly

 Compile:
   gcc -pthread producer_consumer.c -o producer_consumer

 Run (example):
   ./producer_consumer

 Notes:
 - Works on typical Linux systems.
 - Adjust NUM_PRODUCERS, NUM_CONSUMERS, ITEMS_PER_PRODUCER, BUFFER_SIZE as needed.
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 3
#define ITEMS_PER_PRODUCER 6

int buffer[BUFFER_SIZE];
int in = 0;   // next index to insert
int out = 0;  // next index to remove

sem_t empty; // counts empty slots
sem_t full;  // counts filled slots
pthread_mutex_t mutex; // protects buffer, in, out

// For demonstration: produce integers; -1 will be used as "poison pill"
void *producer(void *arg) {
    int id = *((int *)arg);
    for (int i = 0; i < ITEMS_PER_PRODUCER; ++i) {
        int item = id * 100 + i; // generate a simple item (unique)
        sem_wait(&empty);                // wait for empty slot
        pthread_mutex_lock(&mutex);      // enter critical section

        buffer[in] = item;
        printf("[Producer %d] produced %d at buffer[%d]\n", id, item, in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);                 // signal a filled slot

        usleep(100000 + rand() % 200000); // sleep 0.1-0.3s to simulate work
    }

    free(arg);
    return NULL;
}

void *consumer(void *arg) {
    int id = *((int *)arg);
    while (1) {
        sem_wait(&full);                 // wait for an available item
        pthread_mutex_lock(&mutex);      // enter critical section

        int item = buffer[out];
        printf("    [Consumer %d] consumed %d from buffer[%d]\n", id, item, out);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);                // signal an empty slot

        // If item is poison pill (-1), exit loop and terminate consumer
        if (item == -1) {
            printf("    [Consumer %d] received poison pill. Exiting.\n", id);
            break;
        }

        usleep(150000 + rand() % 200000); // sleep 0.15-0.35s to simulate processing
    }

    free(arg);
    return NULL;
}

int main() {
    srand((unsigned)time(NULL));

    pthread_t producers[NUM_PRODUCERS], consumers[NUM_CONSUMERS];

    // initialize semaphores and mutex
    sem_init(&empty, 0, BUFFER_SIZE); // initially all slots empty
    sem_init(&full,  0, 0);           // initially nothing is full
    pthread_mutex_init(&mutex, NULL);

    // create consumer threads first (they will block on 'full')
    for (int i = 0; i < NUM_CONSUMERS; ++i) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        if (pthread_create(&consumers[i], NULL, consumer, id) != 0) {
            perror("pthread_create consumer");
            return 1;
        }
    }

    // create producer threads
    for (int i = 0; i < NUM_PRODUCERS; ++i) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        if (pthread_create(&producers[i], NULL, producer, id) != 0) {
            perror("pthread_create producer");
            return 1;
        }
    }

    // wait for all producers to finish
    for (int i = 0; i < NUM_PRODUCERS; ++i)
        pthread_join(producers[i], NULL);

    // After producers are done, insert one poison pill per consumer so they terminate.
    printf("\n[Main] All producers finished. Inserting %d poison pills to stop consumers.\n\n", NUM_CONSUMERS);
    for (int i = 0; i < NUM_CONSUMERS; ++i) {
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        buffer[in] = -1; // poison pill
        printf("[Main] inserted poison pill at buffer[%d]\n", in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
    }

    // wait for all consumers to finish
    for (int i = 0; i < NUM_CONSUMERS; ++i)
        pthread_join(consumers[i], NULL);

    // cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("\n[Main] All consumers exited. Program complete.\n");
    return 0;
}
