#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

int N = 4;
int M = 10000;

int spin = 0;
int long_cs = 0;

long long balance = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

void* deposit(void* arg) {
    for (int i = 0; i < M; i++) {
        if (spin)
            pthread_spin_lock(&spinlock);
        else
            pthread_mutex_lock(&mutex);

        balance++;

        if (long_cs)
            usleep(100);

        if (spin)
            pthread_spin_unlock(&spinlock);
        else
            pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* withdraw(void* arg) {
    for (int i = 0; i < M; i++) {
        if (spin)
            pthread_spin_lock(&spinlock);
        else
            pthread_mutex_lock(&mutex);

        balance--;

        if (long_cs)
            usleep(100);

        if (spin)
            pthread_spin_unlock(&spinlock);
        else
            pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t threads[N];

    if (argc != 3) {
        printf("Usage: ./problem2 mutex|spin short|long\n");
        return 1;
    }

    if (strcmp(argv[1], "spin") == 0)
        spin = 1;
    else if (strcmp(argv[1], "mutex") != 0)
        return 1;

    if (strcmp(argv[2], "long") == 0)
        long_cs = 1;
    else if (strcmp(argv[2], "short") != 0)
        return 1;

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    for (int i = 0; i < N / 2; i++) {
        pthread_create(&threads[i], NULL, deposit, NULL);
    }

    for (int i = N / 2; i < N; i++) {
        pthread_create(&threads[i], NULL, withdraw, NULL);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Lock: %s\n", argv[1]);
    printf("Critical section: %s\n", argv[2]);
    printf("Final balance: %lld\n", balance);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);

    return 0;
}
