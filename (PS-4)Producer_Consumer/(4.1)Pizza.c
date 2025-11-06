/* producer_consumer.c
   Producer (Simpson) and Consumer (Joey) using POSIX threads, semaphores and mutex.
   Compile: gcc -pthread producer_consumer.c -o producer_consumer
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>     // sleep/usleep
#include <time.h>       // nanosleep for nicer timing

#define BUFFER_SIZE 5      // Size of pizza counter
#define PRODUCE_COUNT 20   // Total pizzas to be produced for demo

int buffer[BUFFER_SIZE];
int in = 0;   // index for next produced item
int out = 0;  // index for next consumed item
int produced_total = 0;
int consumed_total = 0;

// Synchronization primitives
pthread_mutex_t mutex;
sem_t empty;   // counts empty slots
sem_t full;    // counts filled slots

// Simple helper to sleep a small random time (simulate work)
void random_sleep() {
    // sleep between 100ms to 500ms
    int ms = 100 + rand() % 401;
    usleep(ms * 1000);
}

// Producer thread function (Simpson)
void* producer(void* arg) {
    int id = 1; // pizza id counter
    while (1) {
        // Optionally stop after PRODUCE_COUNT pizzas
        if (produced_total >= PRODUCE_COUNT) break;

        sem_wait(&empty);            // wait for at least one empty slot
        pthread_mutex_lock(&mutex);  // enter critical section

        // Produce pizza (place in buffer)
        buffer[in] = id;
        printf("Producer (Simpson) produced pizza #%d at slot %d\n", id, in);
        in = (in + 1) % BUFFER_SIZE;
        produced_total++;
        id++;

        pthread_mutex_unlock(&mutex); // exit critical section
        sem_post(&full);              // signal there's one more full slot

        random_sleep();
    }

    // Optionally inform consumer that production is done by posting full
    // or by other mechanism; here we will just exit and consumer will stop
    printf("Producer: finished producing %d pizzas. Exiting.\n", produced_total);
    return NULL;
}

// Consumer thread function (Joey)
void* consumer(void* arg) {
    while (1) {
        // If we've consumed all produced pizzas and production is finished, stop
        if (consumed_total >= PRODUCE_COUNT) break;

        sem_wait(&full);             // wait for at least one full slot
        pthread_mutex_lock(&mutex);  // enter critical section

        // Consume pizza
        int pizza = buffer[out];
        printf("Consumer (Joey) consumed pizza #%d from slot %d\n", pizza, out);
        out = (out + 1) % BUFFER_SIZE;
        consumed_total++;

        pthread_mutex_unlock(&mutex); // exit critical section
        sem_post(&empty);             // signal there's one more empty slot

        random_sleep();
    }

    printf("Consumer: finished consuming %d pizzas. Exiting.\n", consumed_total);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t prod_tid, cons_tid;

    // Initialize mutex and semaphores
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE); // initially all slots empty
    sem_init(&full, 0, 0);            // initially no pizza

    // Start consumer and producer threads
    if (pthread_create(&prod_tid, NULL, producer, NULL) != 0) {
        perror("Failed to create producer thread");
        exit(EXIT_FAILURE);
    }
    if (pthread_create(&cons_tid, NULL, consumer, NULL) != 0) {
        perror("Failed to create consumer thread");
        exit(EXIT_FAILURE);
    }

    // Wait for both to finish
    pthread_join(prod_tid, NULL);
    pthread_join(cons_tid, NULL);

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("Main: All threads finished. Program exiting.\n");
    return 0;
}
