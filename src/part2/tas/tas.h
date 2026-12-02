#ifndef TAS_H
#define TAS_H

static inline int tas_xchg(volatile int *addr, int val)
{
    __asm__ __volatile__(
        "xchgl %0, %1"
        : "+r"(val), "+m"(*addr)
        :
        : "memory");
    return val;
}

static inline void tas_lock(volatile int *verrou)
{
    while (tas_xchg(verrou, 1) != 0);
}

static inline void tas_unlock(volatile int *verrou)
{
    tas_xchg(verrou, 0);
}

#endif