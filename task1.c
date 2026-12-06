#include <stdio.h>
#include <pthread.h>

int N = 4;
int M = 1000000;

long long counter = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

void* increment(void* arg) {
    for (int i = 0; i < M; i++) {
        counter++;
    }
    return NULL;
}

void* increment_with_mutex(void* arg) {
    for (int i = 0; i < M; i++) {
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* increment_with_spinlock(void* arg) {
    for (int i = 0; i < M; i++) {
        pthread_spin_lock(&spinlock);
        counter++;
        pthread_spin_unlock(&spinlock);
    }
    return NULL;
}

void run(void* (*func)(void*)) {
    pthread_t threads[N];

    counter = 0;

    for (int i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, func, NULL);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Expected value: %lld\n", (long long)N * M);
    printf("Actual value: %lld\n", counter);
}

int main() {
    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    printf("No synchronization:\n");
    run(increment);

    printf("\nMutex:\n");
    run(increment_with_mutex);

    printf("\nSpinlock:\n");
    run(increment_with_spinlock);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);

    return 0;
}
