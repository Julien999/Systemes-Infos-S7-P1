#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "tatas.h"

#define NB_CYCLES 1000000

static int nb_philosophes;
static volatile int *baguettes;

static void *philosophe(void *arg)
{
    int id = *(int *)arg;
    int left = id;
    int right = (left + 1) % nb_philosophes;

    for (int i = 0; i < NB_CYCLES; i++)
    {
        int first = left < right ? left : right;
        int second = left < right ? right : left;
        tatas_lock(&baguettes[first]);
        tatas_lock(&baguettes[second]);
        tatas_unlock(&baguettes[second]);
        tatas_unlock(&baguettes[first]);
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Utilisation : %s <nb_philosophes>\n", argv[0]);
        return EXIT_FAILURE;
    }

    nb_philosophes = atoi(argv[1]);
    if (nb_philosophes < 2)
    {
        fprintf(stderr, "Le nombre de philosophes doit être supérieur ou égal à 2.\n");
        return EXIT_FAILURE;
    }

    pthread_t *threads = malloc((size_t)nb_philosophes * sizeof(*threads));
    int *ids = malloc((size_t)nb_philosophes * sizeof(*ids));
    baguettes = calloc((size_t)nb_philosophes, sizeof(*baguettes));
    if (threads == NULL || ids == NULL || baguettes == NULL)
    {
        perror("allocation");
        free(threads);
        free(ids);
        free((void *)baguettes);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < nb_philosophes; i++)
    {
        ids[i] = i;
        if (pthread_create(&threads[i], NULL, philosophe, &ids[i]) != 0)
        {
            fprintf(stderr, "Échec de création du thread %d.\n", i);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < nb_philosophes; i++)
        pthread_join(threads[i], NULL);

    free((void *)baguettes);
    free(ids);
    free(threads);
    return EXIT_SUCCESS;
}