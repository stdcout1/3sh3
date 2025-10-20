#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>

#define NUM_THREADS 10
int balance = 0;

pthread_mutex_t mutex;
sem_t deposit_sem;
sem_t withdraw_sem;

void *deposit(void *data) {
    int deposit_amount = *(int*) data;
    // wait until we can deposit
    sem_wait(&deposit_sem);
    pthread_mutex_lock(&mutex);
    // check for a valid bank account 
    if (balance + deposit_amount <= 400) {
        printf("Deposting: %i\n", deposit_amount);
        balance += deposit_amount;
        printf("New balance: %i\n", balance);
        if (balance > 0) {
            sem_post(&withdraw_sem); // notify any waiting withdraws 
        }
    }
    if (balance < 400) {
        sem_post(&deposit_sem);
    }
    pthread_mutex_unlock(&mutex);
}


void *withdraw(void *data) {
    int withdraw_amount = *(int*) data;
    sem_wait(&withdraw_sem);
    pthread_mutex_lock(&mutex);

    if (balance - withdraw_amount >= 0) {
        printf("Withdrawing: %i\n", withdraw_amount);
        balance -= withdraw_amount;
        printf("New balance: %i\n", balance);
        if (balance < 400) {
            sem_post(&deposit_sem);
        }
    }

    if (balance > 0) {
        sem_post(&withdraw_sem);
    }



    pthread_mutex_unlock(&mutex);
}

int main(int argc, char *argv[])
{
    pthread_t tid[NUM_THREADS]; 
    pthread_attr_t attr;
    if (!(argc == 2)) {
        return 1;
    }
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("Mutex error\n");
    }
    if (sem_init(&deposit_sem, 0, 1) != 0){
        printf("Semaphore error\n");
    }
    if (sem_init(&withdraw_sem, 0, 0) != 0){
        printf("Semaphore error\n");
    }
    int trasaction_amount = atoi(argv[1]);
    for (int i = 0;i < 7; i++) {
        pthread_attr_init(&attr);
        pthread_create(&tid[i], &attr, deposit, &trasaction_amount);
    }
    for (int i = 7;i < NUM_THREADS; i++) {
        pthread_attr_init(&attr);
        pthread_create(&tid[i], &attr, withdraw, &trasaction_amount);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(tid[i], NULL);
    }
    printf("Final balance: %i", balance);
    return 0;
}


