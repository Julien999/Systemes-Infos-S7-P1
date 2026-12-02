#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct {
    volatile int lock;   // Le verrou tas
    volatile int value;  // La valeur du count du sémaphore
} sem_tas_t;

static inline void sem_tas_init(sem_tas_t *s, int value)
{
    s->lock = 0;
    s->value = value;
}

static inline void sem_tas_wait(sem_tas_t *s)
{
    while (1) {
        tas_lock(&s->lock);
        if (s->value > 0) {
            s->value--;
            tas_unlock(&s->lock);
            return;
        }
        tas_unlock(&s->lock); // Rien n'est dispo donc on réessaie
    }
}

static inline void sem_tas_post(sem_tas_t *s)
{
    tas_lock(&s->lock);
    s->value++;
    tas_unlock(&s->lock);
}

#endif