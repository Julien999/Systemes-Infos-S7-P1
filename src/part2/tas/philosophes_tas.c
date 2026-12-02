#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "tas.h"

#define NB_CYCLES 1000000

int PHILOSOPHES;
volatile int *baguettes;   // Un verrou TAS pour chaque baguettes

void* philosophe (void* arg);
void mange(int id);

void* philosophe (void* arg)
{
    int *id = (int *) arg;
    int left = *id;
    int right = (left + 1) % PHILOSOPHES;

    for (int i = 0; i < NB_CYCLES; i++) {
        // philosophe pense
        if(left<right) {
            tas_lock(&baguettes[left]);
            tas_lock(&baguettes[right]);
        }
        else {
            tas_lock(&baguettes[right]);
            tas_lock(&baguettes[left]);
        }
        // philosophe mange
        tas_unlock(&baguettes[left]);
        tas_unlock(&baguettes[right]);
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

    PHILOSOPHES = atoi(argv[1]);

    if (PHILOSOPHES < 2)
    {
        fprintf(stderr, "Le nombre de philosophes doit être supérieur ou égal à 2.\n");
        return EXIT_FAILURE;
    }

    pthread_t *philosophes = malloc(PHILOSOPHES * sizeof(pthread_t));
    baguettes = calloc(PHILOSOPHES, sizeof(int)); // Toutest les baguettes sont à 0 (libre) avec calloc
    int *ids = malloc(PHILOSOPHES * sizeof(int));

    if (philosophes == NULL || baguettes == NULL || ids == NULL)
    {
        perror("alloc");
        return EXIT_FAILURE;
    }

    // Création des philosophes
    for (int i = 0; i < PHILOSOPHES; i++) {
        ids[i] = i;
        pthread_create(&philosophes[i], NULL, philosophe, &ids[i]);
    }

    // Attente de la fin des threads
    for (int i = 0; i < PHILOSOPHES; i++)
        pthread_join(philosophes[i], NULL);

    free((void *) baguettes);
    free(ids);
    free(philosophes);

    return EXIT_SUCCESS;
}