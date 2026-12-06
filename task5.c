#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int K = 3;
int N = 8;

sem_t printers;
pthread_mutex_t mutex;

int active = 0;

void* routine(void* arg) {
    int id = *(int*)arg;

    printf("Thread %d is waiting\n", id);

    sem_wait(&printers);

    pthread_mutex_lock(&mutex);

    active++;
    printf("Thread %d is printing. Active: %d\n", id, active);

    pthread_mutex_unlock(&mutex);

    usleep(500000);

    pthread_mutex_lock(&mutex);

    active--;
    printf("Thread %d finished. Active: %d\n", id, active);

    pthread_mutex_unlock(&mutex);

    sem_post(&printers);

    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N];

    sem_init(&printers, 0, K);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, routine, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&printers);
    pthread_mutex_destroy(&mutex);

    return 0;
}
