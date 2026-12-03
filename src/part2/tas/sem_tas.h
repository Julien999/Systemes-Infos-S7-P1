#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct
{
    volatile int lock;   // Le verrou TAS
    volatile int value;  // La valeur du compteur du sémaphore
} sem_tas_t;

static inline void sem_tas_init(sem_tas_t *semaphore, int value)
{
    semaphore->lock = 0;
    semaphore->value = value;
}

static inline void sem_tas_wait(sem_tas_t *semaphore)
{
    while (1)
    {
        tas_lock(&semaphore->lock);
        if (semaphore->value > 0)
        {
            semaphore->value--;
            tas_unlock(&semaphore->lock);
            return;
        }
        tas_unlock(&semaphore->lock); // Aucune ressource n'est disponible : nouvelle tentative
    }
}

static inline void sem_tas_post(sem_tas_t *semaphore)
{
    tas_lock(&semaphore->lock);
    semaphore->value++;
    tas_unlock(&semaphore->lock);
}

#endif