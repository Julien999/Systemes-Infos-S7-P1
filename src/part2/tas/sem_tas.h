#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct {
    volatile int lock;   // Le verrou tas
    volatile int value;  // La valeur du count du sémaphore
} sem_tas_t;

static inline void sem_tas_init(sem_tas_t *semaphore, int value)
{
    semaphore->lock = 0; // Init à 0 pour dire qu'il est libre
    semaphore->value = value;
}

static inline void sem_tas_wait(sem_tas_t *semaphore)
{
    while (1) {
        tas_lock(&semaphore->lock);
        if (semaphore->value > 0) {
            semaphore->value--;
            tas_unlock(&semaphore->lock);
            return;
        }
        tas_unlock(&semaphore->lock); // Rien n'est dispo donc on réessaie
    }
}

static inline void sem_tas_post(sem_tas_t *semaphore)
{
    tas_lock(&semaphore->lock);
    semaphore->value++;
    tas_unlock(&semaphore->lock);
}

#endif