#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "sem_tas.h"

#define BUFFER_SIZE 8
#define TOTAL 131072

static int buffer[BUFFER_SIZE];

volatile int mutex = 0; // TAS lock to manage the unique access to the buffer
sem_tas_t empty; // Number of available slots 
sem_tas_t full; // Number of filled slots
int nb_prod;
int nb_cons;

static int in_index = 0;   // Next index to write
static int out_index = 0;  // Next index to read

void *producer(void* id);
void *consumer(void* id);
int quota(int id, int nb);

int main(int argc, char *argv[]) {
    // Check if we have enough argument for the number of producer and consumer
    if (argc < 3) {
        fprintf(stderr, "Missing arguments for the number of producer/consumer\n");
        return EXIT_FAILURE;
    }
    // Translate the strings we got from the agrument into integers.
    nb_prod = atoi(argv[1]);
    nb_cons = atoi(argv[2]);
    if (nb_prod <= 0 || nb_cons <= 0) {
        fprintf(stderr, "The number of threads must be positive\n");
        return EXIT_FAILURE;
    }
    // Init of the semaphores (the TAS lock is already initialised to 0)
    sem_tas_init(&empty, BUFFER_SIZE);
    sem_tas_init(&full, 0);
    

    // Creation of the producer and consumer threads and their ids 
    pthread_t prod[nb_prod];
    pthread_t cons[nb_cons];
    int prod_id[nb_prod];
    int cons_id[nb_cons];

    for (int i = 0; i < nb_prod; i++)
    {
        prod_id[i] = i;
        pthread_create(&prod[i], NULL, producer, &prod_id[i]);
    }
    
    for (int i = 0; i < nb_cons; i++)
    {
        cons_id[i] = i;
        pthread_create(&cons[i], NULL, consumer, &cons_id[i]);
    }

    // We wait for the threads to end
    for (int i = 0; i < nb_prod; i++) pthread_join(prod[i], NULL);
    for (int i = 0; i < nb_cons; i++) pthread_join(cons[i], NULL);

    return EXIT_SUCCESS;
}

void *producer(void* arg) {
    int id = *(int *)arg;
    int n = quota(id, nb_prod);
    for (int i = 0; i < n; i++) {
        for (int i = 0; i < 10000; i++); // Simulated work

        sem_tas_wait(&empty); // Wait for an available slot
        tas_lock(&mutex); // Start of the critical section
        buffer[in_index] = id;
        in_index = (in_index + 1) % BUFFER_SIZE; // % BUFFER_SIZE to "cycle" on buffer
        tas_unlock(&mutex); // End of the critical section
        sem_tas_post(&full); // Free an available slot
    }
    return NULL;
}

void *consumer(void* arg) {
    int id = *(int *)arg;
    int n = quota(id, nb_cons);
    for (int i = 0; i < n; i++) {
        sem_tas_wait(&full); // Wait for an used slot to be freed
        tas_lock(&mutex); // Start of the critical section
        // int item = buffer[out_index]; The consuer can rad in the critical section
        out_index = (out_index + 1) % BUFFER_SIZE;
        tas_unlock(&mutex); // End of the critical section
        sem_tas_post(&empty); // Free used slot

        for (int i = 0; i < 10000; i++); // Simulated work
    }
    return NULL;
}

int quota(int id, int nb_thread) {
    int thread_quota = TOTAL / nb_thread;
    if (id < TOTAL % nb_thread) { 
        thread_quota++;
    }
    return thread_quota;
}