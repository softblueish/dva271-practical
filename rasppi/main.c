#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdatomic.h>
#include <stdbool.h>    

atomic_bool running = true;
int data = 0;
pthread_mutex_t lock;

#define NS_PER_S 1000000000L

/* Lägg till ns nanosekunder till t */
void add_ns(struct timespec *t, long ns) {
    t->tv_nsec += ns;
    while (t->tv_nsec >= NS_PER_S) {
        t->tv_nsec -= NS_PER_S;
        t->tv_sec++;
    }
}

/* Returnerar a - b i nanosekunder */
long diff_ns(const struct timespec *a, const struct timespec *b) {
    return (a->tv_sec - b->tv_sec) * NS_PER_S + (a->tv_nsec - b->tv_nsec);
}

void *produce_function(void *arg ){
    while(running){
        pthread_mutex_lock(&lock);
        data = rand() % 10 + 1;
        printf("Producing data: %d\n", data);
        pthread_mutex_unlock(&lock);
        sleep(rand() % 10 + 1);
    }
    return NULL;
}

void *consume_function(void *arg ){
    while(running){
        pthread_mutex_lock(&lock);
        printf("Consuming data: %d\n", data);
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    return NULL;
}

int main(){
    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);
    pthread_t produce_thread;
    pthread_t consume_thread;
    pthread_create(&produce_thread, NULL, produce_function, NULL);
    pthread_create(&consume_thread, NULL, consume_function, NULL);
    sleep(30);
    printf("Stopping threads...\n");
    running = false;
    pthread_join(produce_thread, NULL);
    pthread_join(consume_thread, NULL);
    printf("Threads stopped. Exiting program.\n");
    return 0;
}