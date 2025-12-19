#ifndef MUTEX_H
#define MUTEX_H

#include <stdatomic.h>

typedef struct mutex {
    atomic_int state;
    // 0 - unlocked
    // 1 - locked (no waiters, fast path)
    // 2 - locked (there are waiters)
} mutex_t;

void mutex_init(mutex_t *m);
void mutex_lock(mutex_t *m);
void mutex_unlock(mutex_t *m);
void mutex_destroy(mutex_t *m);

#endif
