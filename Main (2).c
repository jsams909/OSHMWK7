#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t fork_0 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t fork_1 = PTHREAD_MUTEX_INITIALIZER;

void think(int id) {
    printf("Philosopher %d is thinking.\n", id);
    sleep(1);
}

void eat(int id) {
    printf("Philosopher %d is eating.\n", id);
    sleep(1);
}

void* philosopher(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 3; i++) {  
        think(id);

        if (id == 0) {
            pthread_mutex_lock(&fork_0);
            pthread_mutex_lock(&fork_1);
        } else {
            pthread_mutex_lock(&fork_1);
            pthread_mutex_lock(&fork_0);
        }

        eat(id);

        pthread_mutex_unlock(&fork_0);
        pthread_mutex_unlock(&fork_1);
    }

    return NULL;
}

int main() {
    pthread_t phil[2];
    int ids[2] = {0, 1};

    for (int i = 0; i < 2; i++)
        pthread_create(&phil[i], NULL, philosopher, &ids[i]);

    for (int i = 0; i < 2; i++)
        pthread_join(phil[i], NULL);

    pthread_mutex_destroy(&fork_0);
    pthread_mutex_destroy(&fork_1);
    return 0;
}