#ifndef RWLOCK_H
#define RWLOCK_H

#include <stdatomic.h>

typedef struct rwlock {
    atomic_int state;           // >=0 readers count, -1 writer active
    atomic_int writers_waiting; // number of waiting writers
} rwlock_t;

void rwlock_init(rwlock_t *rw);
void rwlock_destroy(rwlock_t *rw);

void rwlock_rdlock(rwlock_t *rw);
void rwlock_wrlock(rwlock_t *rw);
void rwlock_unlock(rwlock_t *rw);

#endif
