#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "sem_tatas.h"

#define BUFFER_SIZE 8
#define TOTAL 131072

static int buffer[BUFFER_SIZE];
static volatile int mutex;
static sem_tatas_t empty;
static sem_tatas_t full;
static int nb_prod;
static int nb_cons;
static int in_index;
static int out_index;

static int quota(int id, int nb_threads)
{
    int thread_quota = TOTAL / nb_threads;
    if (id < TOTAL % nb_threads)
        thread_quota++;
    return thread_quota;
}

static void *producer(void *arg)
{
    int id = *(int *)arg;
    int count = quota(id, nb_prod);

    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < 10000; j++)
        {
        }

        sem_tatas_wait(&empty);
        tatas_lock(&mutex);
        buffer[in_index] = id;
        in_index = (in_index + 1) % BUFFER_SIZE;
        tatas_unlock(&mutex);
        sem_tatas_post(&full);
    }
    return NULL;
}

static void *consumer(void *arg)
{
    int id = *(int *)arg;
    int count = quota(id, nb_cons);

    for (int i = 0; i < count; i++)
    {
        sem_tatas_wait(&full);
        tatas_lock(&mutex);
        (void)buffer[out_index];
        out_index = (out_index + 1) % BUFFER_SIZE;
        tatas_unlock(&mutex);
        sem_tatas_post(&empty);

        for (int j = 0; j < 10000; j++)
        {
        }
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Utilisation : %s <nb_producteurs> <nb_consommateurs>\n", argv[0]);
        return EXIT_FAILURE;
    }

    nb_prod = atoi(argv[1]);
    nb_cons = atoi(argv[2]);
    if (nb_prod <= 0 || nb_cons <= 0)
    {
        fprintf(stderr, "Le nombre de threads doit être positif.\n");
        return EXIT_FAILURE;
    }

    sem_tatas_init(&empty, BUFFER_SIZE);
    sem_tatas_init(&full, 0);

    pthread_t *producers = malloc((size_t)nb_prod * sizeof(*producers));
    pthread_t *consumers = malloc((size_t)nb_cons * sizeof(*consumers));
    int *producer_ids = malloc((size_t)nb_prod * sizeof(*producer_ids));
    int *consumer_ids = malloc((size_t)nb_cons * sizeof(*consumer_ids));
    if (producers == NULL || consumers == NULL ||
        producer_ids == NULL || consumer_ids == NULL)
    {
        perror("allocation");
        free(producers);
        free(consumers);
        free(producer_ids);
        free(consumer_ids);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < nb_prod; i++)
    {
        producer_ids[i] = i;
        if (pthread_create(&producers[i], NULL, producer, &producer_ids[i]) != 0)
        {
            fprintf(stderr, "Échec de création du producteur %d.\n", i);
            return EXIT_FAILURE;
        }
    }
    for (int i = 0; i < nb_cons; i++)
    {
        consumer_ids[i] = i;
        if (pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]) != 0)
        {
            fprintf(stderr, "Échec de création du consommateur %d.\n", i);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < nb_prod; i++)
        pthread_join(producers[i], NULL);
    for (int i = 0; i < nb_cons; i++)
        pthread_join(consumers[i], NULL);

    free(producers);
    free(consumers);
    free(producer_ids);
    free(consumer_ids);
    return EXIT_SUCCESS;
}