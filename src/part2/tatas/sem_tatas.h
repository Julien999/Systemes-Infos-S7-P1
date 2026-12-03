#ifndef SEM_TATAS_H
#define SEM_TATAS_H

#include "tatas.h"

typedef struct
{
    volatile int lock;
    volatile int value;
} sem_tatas_t;

static inline void sem_tatas_init(sem_tatas_t *semaphore, int value)
{
    semaphore->lock = 0;
    semaphore->value = value;
}

static inline void sem_tatas_wait(sem_tatas_t *semaphore)
{
    while (1)
    {
        tatas_lock(&semaphore->lock);
        if (semaphore->value > 0)
        {
            semaphore->value--;
            tatas_unlock(&semaphore->lock);
            return;
        }
        tatas_unlock(&semaphore->lock);
    }
}

static inline void sem_tatas_post(sem_tatas_t *semaphore)
{
    tatas_lock(&semaphore->lock);
    semaphore->value++;
    tatas_unlock(&semaphore->lock);
}

#endif