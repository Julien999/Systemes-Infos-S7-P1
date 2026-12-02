#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "sem_tatas.h"

#define TOTAL_READ_COUNT 25400
#define TOTAL_WRITE_COUNT 6400

static sem_tatas_t reader_sem;
static sem_tatas_t writer_sem;
static volatile int mutex_readcount;
static volatile int mutex_writecount;
static int readcount;
static int writecount;
static int *reads_per_reader;
static int *writes_per_writer;

static void db_access(void)
{
    for (int i = 0; i < 10000; i++)
    {
    }
}

static void *reader(void *arg)
{
    int id = *(int *)arg;
    for (int i = 0; i < reads_per_reader[id]; i++)
    {
        sem_tatas_wait(&reader_sem);
        tatas_lock(&mutex_readcount);
        readcount++;
        if (readcount == 1)
            sem_tatas_wait(&writer_sem);
        tatas_unlock(&mutex_readcount);
        sem_tatas_post(&reader_sem);

        db_access();

        tatas_lock(&mutex_readcount);
        readcount--;
        if (readcount == 0)
            sem_tatas_post(&writer_sem);
        tatas_unlock(&mutex_readcount);
    }
    return NULL;
}

static void *writer(void *arg)
{
    int id = *(int *)arg;
    for (int i = 0; i < writes_per_writer[id]; i++)
    {
        tatas_lock(&mutex_writecount);
        writecount++;
        if (writecount == 1)
            sem_tatas_wait(&reader_sem);
        tatas_unlock(&mutex_writecount);

        sem_tatas_wait(&writer_sem);
        db_access();
        sem_tatas_post(&writer_sem);

        tatas_lock(&mutex_writecount);
        writecount--;
        if (writecount == 0)
            sem_tatas_post(&reader_sem);
        tatas_unlock(&mutex_writecount);
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Utilisation : %s <nb_lecteurs> <nb_ecrivains>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int reader_count = atoi(argv[1]);
    int writer_count = atoi(argv[2]);
    if (reader_count <= 0 || writer_count <= 0)
    {
        fprintf(stderr, "Les nombres de threads doivent être positifs.\n");
        return EXIT_FAILURE;
    }

    reads_per_reader = malloc((size_t)reader_count * sizeof(*reads_per_reader));
    writes_per_writer = malloc((size_t)writer_count * sizeof(*writes_per_writer));
    pthread_t *readers = malloc((size_t)reader_count * sizeof(*readers));
    pthread_t *writers = malloc((size_t)writer_count * sizeof(*writers));
    int *reader_ids = malloc((size_t)reader_count * sizeof(*reader_ids));
    int *writer_ids = malloc((size_t)writer_count * sizeof(*writer_ids));
    if (reads_per_reader == NULL || writes_per_writer == NULL ||
        readers == NULL || writers == NULL || reader_ids == NULL || writer_ids == NULL)
    {
        perror("allocation");
        free(reads_per_reader);
        free(writes_per_writer);
        free(readers);
        free(writers);
        free(reader_ids);
        free(writer_ids);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < reader_count; i++)
    {
        reads_per_reader[i] = TOTAL_READ_COUNT / reader_count;
        if (i < TOTAL_READ_COUNT % reader_count)
            reads_per_reader[i]++;
    }
    for (int i = 0; i < writer_count; i++)
    {
        writes_per_writer[i] = TOTAL_WRITE_COUNT / writer_count;
        if (i < TOTAL_WRITE_COUNT % writer_count)
            writes_per_writer[i]++;
    }

    sem_tatas_init(&reader_sem, 1);
    sem_tatas_init(&writer_sem, 1);

    for (int i = 0; i < reader_count; i++)
    {
        reader_ids[i] = i;
        if (pthread_create(&readers[i], NULL, reader, &reader_ids[i]) != 0)
        {
            fprintf(stderr, "Échec de création du lecteur %d.\n", i);
            return EXIT_FAILURE;
        }
    }
    for (int i = 0; i < writer_count; i++)
    {
        writer_ids[i] = i;
        if (pthread_create(&writers[i], NULL, writer, &writer_ids[i]) != 0)
        {
            fprintf(stderr, "Échec de création de l'écrivain %d.\n", i);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < reader_count; i++)
        pthread_join(readers[i], NULL);
    for (int i = 0; i < writer_count; i++)
        pthread_join(writers[i], NULL);

    free(reads_per_reader);
    free(writes_per_writer);
    free(readers);
    free(writers);
    free(reader_ids);
    free(writer_ids);
    return EXIT_SUCCESS;
}