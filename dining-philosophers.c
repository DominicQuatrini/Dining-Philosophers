#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// initialize FIFO queue
#define max_size 5
int queue[max_size] = {0};
int count = 0;

void enqueue(int value) {
    if(count == max_size) return;
    queue[count] = value;
    count++;
}
void dequeue() {
    if(count == 0) return;
    for(int i = 0; i < count - 1; i++) {
        queue[i] = queue[i+1];
    }
    queue[count - 1] = 0;
    count--;
}
int peek() {
    if(count ==0) return -1;
    return queue[0];
}

pthread_mutex_t mutex;
pthread_cond_t cond;

// initialize chopsticks array and philosophers' id array
int chopsticks_avail[max_size];
pthread_t philosophers[max_size];

void *philosopher_thread(void *arg) {
    // converts pointer with no data type into int pointer, stores that pointer value to id
    int id = *((int *)arg);
    // frees the allocated memory
    free(arg);
    while(1) {
        printf("philosopher %d thinking \n", id);
        sleep(rand() % 3 +1);
        printf("philosopher %d is hungry \n", id);

        pthread_mutex_lock(&mutex);
        enqueue(id);
        while(peek() != id || chopsticks_avail[id % 5] == 0 || chopsticks_avail[(id + 1) % 5] == 0) {
            pthread_cond_wait(&cond, &mutex);
        }
        // pick up both chopsticks
        chopsticks_avail[id % 5] = 0;
        chopsticks_avail[(id + 1) % 5] = 0;
        pthread_mutex_unlock(&mutex);

        printf("philosopher %d is eating \n", id);
        sleep(rand() % 3 + 1);

        // put down both chopsticks and remove self from queue
        pthread_mutex_lock(&mutex);
        chopsticks_avail[id % 5] = 1;
        chopsticks_avail[(id + 1) % 5] = 1;

        dequeue();
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&mutex);
    }
}

int main() {
    // initialize mutex, condition variable, set chopsticks to available, seed randomness
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
    for(int i = 0; i < max_size; i++) {
        chopsticks_avail[i] = 1;
    }
    srand(time(NULL));
    
    // initialize philosopher threads
    for (int i = 0; i < max_size; i++) {
        int *id = malloc(sizeof(int)); // memory allocated for id value of each thread
        *id = i + 1;
        pthread_create(&philosophers[i], NULL, philosopher_thread, id); // starts student threads
    }
    sleep(30);
    printf("\nsimulation complete \n");
    exit(0);
}