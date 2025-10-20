#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_THREADS 6
int balance = 0;

pthread_mutex_t mutex;

void *deposit(void *data) {
    int deposit_amount = *(int*) data;
    printf("Deposting: %i\n", deposit_amount);
    pthread_mutex_lock(&mutex);
    balance += deposit_amount;
    pthread_mutex_unlock(&mutex);
    printf("New balance: %i\n", balance);
}


void *withdraw(void *data) {
    int withdraw_amount = *(int*) data;
    printf("Withdrawing: %i\n", withdraw_amount);
    pthread_mutex_lock(&mutex);
    balance -= withdraw_amount;
    pthread_mutex_unlock(&mutex);
    printf("New balance: %i\n", balance);
}

int main(int argc, char *argv[])
{
    pthread_t tid[NUM_THREADS]; 
    pthread_attr_t attr;
    if (!(argc == 3)) {
        return 1;
    }
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("Mutex error\n");
    }
    int deposit_amount = atoi(argv[1]);
    int withdraw_amount = atoi(argv[2]);
    for (int i = 0;i < NUM_THREADS/2; i++) {
        pthread_attr_init(&attr);
        pthread_create(&tid[i], &attr, deposit, &deposit_amount);
    }
    for (int i = NUM_THREADS/2;i < NUM_THREADS; i++) {
        pthread_attr_init(&attr);
        pthread_create(&tid[i], &attr, withdraw, &withdraw_amount);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(tid[i], NULL);
    }
    printf("Final balance: %i", balance);
    return 0;
}


