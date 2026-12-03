#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 8
#define TOTAL 131072

static int buffer[BUFFER_SIZE];

pthread_mutex_t mutex; // Protège l'accès exclusif au tampon
sem_t empty; // Nombre de cases disponibles
sem_t full; // Nombre de cases occupées
int nb_prod;
int nb_cons;

static int in_index = 0;   // Prochain indice d'écriture
static int out_index = 0;  // Prochain indice de lecture

void *producer(void* id);
void *consumer(void* id);
int quota(int id, int nb);

int main(int argc, char *argv[])
{
    // Vérifie que le nombre d'arguments pour les producteurs et consommateurs est suffisant
    if (argc < 3)
    {
        fprintf(stderr, "Missing arguments for the number of producer/consumer\n");
        return EXIT_FAILURE;
    }
    // Convertit les chaînes des arguments en nombres entiers.
    nb_prod = atoi(argv[1]);
    nb_cons = atoi(argv[2]);
    if (nb_prod <= 0 || nb_cons <= 0)
    {
        fprintf(stderr, "The number of threads must be positive\n");
        return EXIT_FAILURE;
    }
    // Initialise le mutex et les sémaphores
    pthread_mutex_init(&mutex, NULL); 
    sem_init(&empty, 0, BUFFER_SIZE); 
    sem_init(&full, 0, 0);
    
    // Création des threads des producteurs et des consommateurs, ainsi que de leurs identifiants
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

    // Attend la fin des threads
    for (int i = 0; i < nb_prod; i++) pthread_join(prod[i], NULL);
    for (int i = 0; i < nb_cons; i++) pthread_join(cons[i], NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return EXIT_SUCCESS;
}

void *producer(void* arg)
{
    int id = *(int *)arg;
    int n = quota(id, nb_prod);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < 10000; j++); // Travail simulé

        sem_wait(&empty); // Attend qu'une case soit disponible
        pthread_mutex_lock(&mutex); // Début de la section critique
        buffer[in_index] = id;
        in_index = (in_index + 1) % BUFFER_SIZE; // Le modulo fait circuler l'indice dans le tampon
        pthread_mutex_unlock(&mutex); // Fin de la section critique
        sem_post(&full); // Signale qu'une case est occupée
    }
    return NULL;
}

void *consumer(void* arg)
{
    int id = *(int *)arg;
    int n = quota(id, nb_cons);
    for (int i = 0; i < n; i++)
    {
        sem_wait(&full); // Attend qu'une case soit occupée
        pthread_mutex_lock(&mutex); // Début de la section critique
        int value = buffer[out_index]; // On utilise la valeur du buffer
        out_index = (out_index + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&mutex); // Fin de la section critique
        sem_post(&empty); // Signale qu'une case est libre

        for (int j = 0; j < 10000; j++); // Travail simulé
    }
    return NULL;
}

int quota(int id, int nb_thread)
{
    int thread_quota = TOTAL / nb_thread;
    if (id < TOTAL % nb_thread)
    {
        thread_quota++;
    }
    return thread_quota;
}