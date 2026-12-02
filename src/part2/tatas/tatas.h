#ifndef TATAS_H
#define TATAS_H

#include "../tas/tas.h"

static inline void tatas_lock(volatile int *verrou)
{
    while (1)
    {
        while (__atomic_load_n(verrou, __ATOMIC_RELAXED) != 0)
        {
        }

        if (tas_xchg(verrou, 1) == 0)
            return;
    }
}

static inline void tatas_unlock(volatile int *verrou)
{
    tas_xchg(verrou, 0);
}

#endif