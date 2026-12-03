#ifndef TAS_H
#define TAS_H

static inline int tas_xchg(volatile int *address, int new_value)
{
    __asm__ __volatile__(
        "xchgl %0, %1" // Echange atomique de new_value et *address
        : "+r"(new_value), "+m"(*address) // new_value dans un registre, *address directement en mémoire
        :
        : "memory"); // Barrière pour le compilateur
    return new_value; // Return de l'ancienne valeur de *address
}

static inline void tas_lock(volatile int *lock)
{
    while (tas_xchg(lock, 1) != 0)
    { /* La boucle */ }
}

static inline void tas_unlock(volatile int *lock)
{
    tas_xchg(lock, 0);
}

#endif