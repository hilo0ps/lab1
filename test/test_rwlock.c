#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <pthread.h>
#include "rwlock.h"

static rwlock_t rw;
static int shared_value;

static void* reader(void* arg) {
    (void)arg;
    for (int i = 0; i < 20000; i++) {
        rwlock_rdlock(&rw);
        int x = shared_value;
        if (x < 0) fail_msg("shared_value < 0");
        rwlock_unlock(&rw);
    }
    return NULL;
}

static void* writer(void* arg) {
    (void)arg;
    for (int i = 0; i < 5000; i++) {
        rwlock_wrlock(&rw);
        shared_value++;
        rwlock_unlock(&rw);
    }
    return NULL;
}

static void test_rwlock_basic(void **state) {
    (void)state;

    rwlock_init(&rw);
    shared_value = 0;

    pthread_t r1, r2, r3, w1;
    pthread_create(&r1, NULL, reader, NULL);
    pthread_create(&r2, NULL, reader, NULL);
    pthread_create(&r3, NULL, reader, NULL);
    pthread_create(&w1, NULL, writer, NULL);

    pthread_join(r1, NULL);
    pthread_join(r2, NULL);
    pthread_join(r3, NULL);
    pthread_join(w1, NULL);

    assert_int_equal(shared_value, 5000);

    rwlock_destroy(&rw);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_rwlock_basic),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
