#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include<time.h>
#define BUFFER_SIZE 5
#define NUM_THREADS 5

typedef struct {
    int a, b;
    char op;
} Task;

Task buffer[BUFFER_SIZE];
int in = 0, out = 0;
sem_t empty, full, mutex;
FILE *fp;

int calculate(int a, int b, char op, int *valid) {
    *valid = 1;
    //printf("calculating %d %c %d \n",a,op,b);
    switch(op) {
        case '+': printf("calculating %d %c %d \n",a,op,b);return a+b;
        case '-': printf("calculating %d %c %d \n",a,op,b);return a-b;
        case '*': printf("calculating %d %c %d \n",a,op,b);return a*b;
        case '/':
            if (b == 0) { *valid = 0; return 0; }
            printf("calculating %d %c %d \n",a,op,b);return a/b;
        case 'q': *valid = -1; return 0; // Exit signal
        default: *valid = 0; return 0;
    }
}

void* producer(void* arg) {
    char ops[] = {'+', '-', '*', '/','^'};int i;
    srand(time(NULL));
    for( i = 0; i < 5; i++) {
        Task t = {rand() % 50, rand() % 50, ops[rand() % 5]};
        sem_wait(&empty);
        sem_wait(&mutex);
        buffer[in] = t;
        printf("server produced %d %c %d \n",t.a,t.op,t.b);
        in = (in + 1) % BUFFER_SIZE;
        sem_post(&mutex);
        sem_post(&full);
    }

    // Send exit signal to all workers
    for( i = 0; i < NUM_THREADS; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);
        buffer[in].op = 'q';
        in = (in + 1) % BUFFER_SIZE;
        sem_post(&mutex);
        sem_post(&full);
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *((int*)arg);
    while(1) {
        sem_wait(&full);
        sem_wait(&mutex);
        Task t = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        printf("consumer read  %d %c %d \n",t.a,t.op,t.b);
        sem_post(&mutex);
        sem_post(&empty);

        int valid;
        int result = calculate(t.a, t.b, t.op, &valid);
        if(valid == -1) break; // Proper exit

        if(valid) {
            fprintf(fp, "T %d: %d %c %d = %d\n", id, t.a, t.op, t.b, result);
        } else {
            fprintf(fp, "T %d: %d %c %d = Error\n", id, t.a, t.op, t.b);
        }
        fflush(fp);
    }
    return NULL;
}

int main() {
    pthread_t prod, cons[NUM_THREADS];
    int ids[NUM_THREADS];
    fp = fopen("result.txt", "w");
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);
    int i;
    pthread_create(&prod, NULL, producer, NULL);
    for( i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&cons[i], NULL, consumer, &ids[i]);
    }

    pthread_join(prod, NULL);
    for( i = 0; i < NUM_THREADS; i++) {
        pthread_join(cons[i], NULL); // Wait for workers to finish
    }

    fclose(fp);
    sem_destroy(&empty); sem_destroy(&full); sem_destroy(&mutex);
    return 0;
}