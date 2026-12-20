#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdatomic.h>
#include <stdbool.h>    
#include <string.h>

#define NS_PER_S 1000000000L

//#define FIFOPRIORITY
#define NANOSLEEP

long sleep_latency_array[1000];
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

#ifndef NANOSLEEP
void *thread_sleeper(void *arg) { // Fall 2
    struct timespec next, now;
    printf("Starting thread_sleeper...\n");
    for(int i = 0; i < 1000; i++){
        clock_gettime(CLOCK_REALTIME, &next);
        add_ns(&next, 10000000); // Add 10 milliseconds to next
        usleep(10000); // Sleep for 10 milliseconds
        clock_gettime(CLOCK_REALTIME, &now);
        sleep_latency_array[i] = diff_ns(&now, &next); // 10 ms
    }
}
#else
void *thread_sleeper(void *arg) {
    printf("Starting thread_sleeper...\n");
    struct timespec next, now;
    clock_gettime(CLOCK_MONOTONIC, &next);
    for(int i = 0; i < 1000; i++){
        add_ns(&next, 10000000L);
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL);
        clock_gettime(CLOCK_MONOTONIC, &now);
        sleep_latency_array[i] = diff_ns(&now, &next); // 10 ms
    }
}
#endif


int main(){
    srand(time(NULL));
    pthread_t thread;
    #ifndef FIFOPRIORITY
    pthread_create(&thread, NULL, thread_sleeper, NULL);
    #else
    pthread_attr_t attr;
    struct sched_param param = { .sched_priority = 80 };

    pthread_attr_init(&attr);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    pthread_attr_setschedparam(&attr, &param);

    int err = pthread_create(&thread, &attr, thread_sleeper, NULL);
    if (err != 0) {
        printf("pthread_create: %s\n", strerror(err));
    }
    pthread_attr_destroy(&attr);
    #endif
    pthread_join(thread, NULL);
    printf("Threads stopped. Printing the 20 first values of latency and jitter:\n");
    for(int i = 0; i < 20; i++){
        printf("[%d] Latency: %ld ns\n", i, sleep_latency_array[i]);
    }
    long avg_latency = 0;
    for(int i = 0; i < 1000; i++){
        avg_latency += sleep_latency_array[i];
    }
    avg_latency /= 1000;
    long pos_jitter = avg_latency;
    long neg_jitter = avg_latency;
    for(int i = 0; i < 1000; i++){
        if(pos_jitter < sleep_latency_array[i]) 
            pos_jitter = sleep_latency_array[i];
        if(neg_jitter > sleep_latency_array[i]) 
            neg_jitter = sleep_latency_array[i];
    }
    printf("Average latency: %ld ns\n", avg_latency);
    printf("Max jitter: %ld ns\n", pos_jitter);
    printf("Min jitter: %ld ns\n", neg_jitter);
    return 0;
}