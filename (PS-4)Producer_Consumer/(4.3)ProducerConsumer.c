/*
 * file_producer_consumer.c
 * Producer-Consumer synchronization using mutex and binary semaphores
 * Shared resource = file (shared.txt)
 *
 * Compile: gcc -pthread file_producer_consumer.c -o file_pc
 * Run: ./file_pc
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

// Shared file
#define FILE_NAME "shared.txt"

// Synchronization primitives
pthread_mutex_t mutex;
sem_t empty;  // file is empty — producer can write
sem_t full;   // file is full — consumer can read

// Function declarations
void* producer(void* arg);
void* consumer(void* arg);

void* producer(void* arg) {
    while (1) {
        // Wait until file is empty (consumer done reading)
        sem_wait(&empty);

        // Lock mutex before accessing file
        pthread_mutex_lock(&mutex);

        // Generate random number 0–9
        int num = rand() % 10;

        // Write to file
        FILE* fp = fopen(FILE_NAME, "w");
        if (fp == NULL) {
            perror("Error opening file for writing");
            exit(1);
        }
        fprintf(fp, "%d\n", num);
        fclose(fp);

        printf("Producer: produced %d\n", num);

        pthread_mutex_unlock(&mutex);

        // Signal that file now has data
        sem_post(&full);

        // Sleep random 0–100 ms
        usleep((rand() % 101) * 1000);
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        // Wait until file has data
        sem_wait(&full);

        // Lock mutex before accessing file
        pthread_mutex_lock(&mutex);

        // Read from file
        FILE* fp = fopen(FILE_NAME, "r");
        if (fp == NULL) {
            perror("Error opening file for reading");
            exit(1);
        }
        int num;
        fscanf(fp, "%d", &num);
        fclose(fp);

        printf("Consumer: consumed %d\n", num);

        pthread_mutex_unlock(&mutex);

        // Signal that file is now empty again
        sem_post(&empty);
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t prodThread, consThread;

    // Initialize mutex and semaphores
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, 1); // File initially empty
    sem_init(&full, 0, 0);  // File initially empty => full = 0

    // Create threads
    pthread_create(&prodThread, NULL, producer, NULL);
    pthread_create(&consThread, NULL, consumer, NULL);

    // Wait for both threads (infinite loop in this simulation)
    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);

    // Destroy mutex and semaphores
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}
