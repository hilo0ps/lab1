#define _GNU_SOURCE
#include "mutex.h"

#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>

static int futex_wait(atomic_int *addr, int expected) {
    return syscall(SYS_futex, (int*)addr, FUTEX_WAIT, expected, NULL, NULL, 0);
}

static int futex_wake(atomic_int *addr, int count) {
    return syscall(SYS_futex, (int*)addr, FUTEX_WAKE, count, NULL, NULL, 0);
}

void mutex_init(mutex_t *m) {
    atomic_store(&m->state, 0);
}

void mutex_destroy(mutex_t *m) {
    (void)m;
}

void mutex_lock(mutex_t *m) {
    int expected = 0;

    // fast path: 0 -> 1
    if (atomic_compare_exchange_strong(&m->state, &expected, 1)) {
        return;
    }

    // slow path
    for (;;) {
        int old = atomic_exchange(&m->state, 2);
        if (old == 0) {
            // lock was free
            return;
        }

        // wait while locked with waiters
        futex_wait(&m->state, 2);
    }
}

void mutex_unlock(mutex_t *m) {
    int old = atomic_exchange(&m->state, 0);
    if (old == 2) {
        futex_wake(&m->state, 1);
    }
}
