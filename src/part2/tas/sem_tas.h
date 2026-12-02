#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct {
    volatile int lock;   // Le verrou tas
    volatile int value;  // La valeur du count du sémaphore
} sem_tas_t;

static inline void sem_tas_init(sem_tas_t *sem, int value)
{
    sem->lock = 0; // Init à 0 pour dire qu'il est libre
    sem->value = value;
}

static inline void sem_tas_wait(sem_tas_t *sem)
{
    while (1) {
        tas_lock(&sem->lock);
        if (sem->value > 0) {
            sem->value--;
            tas_unlock(&sem->lock);
            return;
        }
        tas_unlock(&sem->lock); // Rien n'est dispo donc on réessaie
    }
}

static inline void sem_tas_post(sem_tas_t *sem)
{
    tas_lock(&sem->lock);
    sem->value++;
    tas_unlock(&sem->lock);
}

#endif