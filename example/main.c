#include <stdio.h>
#include <pthread.h>
#include "mutex.h"

static mutex_t m;
static int counter = 0;

static void* worker(void* arg) {
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        mutex_lock(&m);
        counter++;
        mutex_unlock(&m);
    }
    return NULL;
}

int main() {
    mutex_init(&m);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("counter=%d\n", counter);

    mutex_destroy(&m);
    return 0;
}
