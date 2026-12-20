#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

pthread_t thread[10];
#include <time.h>

void *thread_function(void *arg ){
    int *n = arg;
    sleep(rand() % 10 + 1);
    printf("Response from thread %d\n", *n);
    free(n);
    return NULL;
}

void *ping_thread_function(void *arg ){
    while(1){
        printf("Ping from ping thread!\n");
        sleep(1);
    }
    return NULL;
}

int main(){
    srand(time(NULL));
    for(int i = 0; i < 10; i++){
        int *n = malloc(sizeof(int));
        *n = i;
        pthread_create(&thread[i], NULL, thread_function, n);
    }
    pthread_t ping_thread;
    pthread_create(&ping_thread, NULL, ping_thread_function, NULL);
    printf("Waiting from main thread!\n");
    for(int i = 0; i < 10; i++){
        pthread_join(thread[i], NULL);
    }
    printf("All threads have finished.\n");
    pthread_cancel(ping_thread);
    printf("Waiting for ping thread to finish...\n");
    pthread_join(ping_thread, NULL);
    printf("Ping thread has been cancelled.\n");
    return 0;
}