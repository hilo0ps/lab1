#define _GNU_SOURCE
#include "rwlock.h"

#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <limits.h>

static int futex_wait(atomic_int *addr, int expected) {
    return syscall(SYS_futex, (int*)addr, FUTEX_WAIT, expected, NULL, NULL, 0);
}

static int futex_wake(atomic_int *addr, int count) {
    return syscall(SYS_futex, (int*)addr, FUTEX_WAKE, count, NULL, NULL, 0);
}

void rwlock_init(rwlock_t *rw) {
    atomic_store(&rw->state, 0);
    atomic_store(&rw->writers_waiting, 0);
}

void rwlock_destroy(rwlock_t *rw) {
    (void)rw;
}

void rwlock_rdlock(rwlock_t *rw) {
    for (;;) {
        // writer preference: if writers are waiting, readers slow down
        int ww = atomic_load(&rw->writers_waiting);
        while (ww > 0) {
            futex_wait(&rw->writers_waiting, ww);
            ww = atomic_load(&rw->writers_waiting);
        }

        int s = atomic_load(&rw->state);

        // writer active -> wait
        while (s < 0) {
            futex_wait(&rw->state, s);
            s = atomic_load(&rw->state);
        }

        // try increment readers
        if (atomic_compare_exchange_weak(&rw->state, &s, s + 1)) {
            return;
        }
    }
}

void rwlock_wrlock(rwlock_t *rw) {
    atomic_fetch_add(&rw->writers_waiting, 1);

    for (;;) {
        int expected = 0;
        // need no readers and no writer
        if (atomic_compare_exchange_weak(&rw->state, &expected, -1)) {
            atomic_fetch_sub(&rw->writers_waiting, 1);
            futex_wake(&rw->writers_waiting, INT_MAX);
            return;
        }

        int cur = atomic_load(&rw->state);
        futex_wait(&rw->state, cur);
    }
}

void rwlock_unlock(rwlock_t *rw) {
    int s = atomic_load(&rw->state);

    if (s == -1) {
        // writer unlock
        atomic_store(&rw->state, 0);
        futex_wake(&rw->state, INT_MAX);
        futex_wake(&rw->writers_waiting, INT_MAX);
        return;
    }

    // reader unlock
    int prev = atomic_fetch_sub(&rw->state, 1);
    if (prev == 1) {
        // last reader
        futex_wake(&rw->state, INT_MAX);
    }
}
