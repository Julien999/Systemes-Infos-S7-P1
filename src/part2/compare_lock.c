#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#ifdef USE_TATAS
#include "tatas/tatas.h"
#define lock_acquire tatas_lock
#define lock_release tatas_unlock
#else
#include "tas/tas.h"
#define lock_acquire tas_lock
#define lock_release tas_unlock
#endif

#define TOTAL_CS 32768   // Nombre total de sections critiques, quel que soit N

volatile int verrou = 0; // Verrou partagé (0 = libre)
long compteur = 0;       // Sert uniquement à vérifier l'exclusion mutuelle
int nb_threads;

int quota(int id, int nb_thread);

void *worker(void *arg)
{
    int id = *(int *)arg;
    int n = quota(id, nb_threads);

    for (int i = 0; i < n; i++)
    {
        lock_acquire(&verrou);
        for (int j = 0; j < 10000; j++);   // Section critique simulée
        compteur++;
        lock_release(&verrou);
        // Pas d'attente entre deux tentatives d'accès
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Utilisation : %s <nb_threads>\n", argv[0]);
        return EXIT_FAILURE;
    }

    nb_threads = atoi(argv[1]);
    if (nb_threads <= 0)
    {
        fprintf(stderr, "Le nombre de threads doit être positif.\n");
        return EXIT_FAILURE;
    }

    pthread_t threads[nb_threads];
    int ids[nb_threads];

    for (int i = 0; i < nb_threads; i++)
    {
        ids[i] = i;
        pthread_create(&threads[i], NULL, worker, &ids[i]);
    }

    for (int i = 0; i < nb_threads; i++)
        pthread_join(threads[i], NULL);

    // Vérification : toutes les sections critiques ont bien été exécutées
    if (compteur != TOTAL_CS)
    {
        fprintf(stderr, "Erreur : compteur = %ld (attendu %d)\n", compteur, TOTAL_CS);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Répartit TOTAL_CS entre les threads (gère aussi un éventuel reste)
int quota(int id, int nb_thread)
{
    int thread_quota = TOTAL_CS / nb_thread;
    if (id < TOTAL_CS % nb_thread)
        thread_quota++;
    return thread_quota;
}