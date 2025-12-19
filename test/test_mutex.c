#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <pthread.h>
#include "mutex.h"

static mutex_t m;
static int counter;

static void* thr(void* arg) {
    int loops = *(int*)arg;
    for (int i = 0; i < loops; i++) {
        mutex_lock(&m);
        counter++;
        mutex_unlock(&m);
    }
    return NULL;
}

static void test_mutex_counter(void **state) {
    (void)state;

    mutex_init(&m);
    counter = 0;

    int loops = 50000;
    pthread_t t1, t2, t3, t4;

    pthread_create(&t1, NULL, thr, &loops);
    pthread_create(&t2, NULL, thr, &loops);
    pthread_create(&t3, NULL, thr, &loops);
    pthread_create(&t4, NULL, thr, &loops);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    assert_int_equal(counter, loops * 4);

    mutex_destroy(&m);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_mutex_counter),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
