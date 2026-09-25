#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <semaphore.h>

static const int runs = 1000000;
long global_c = 0;


pthread_barrier_t barr;
sem_t c_mutex;
pthread_mutex_t forks[5];


// Note the argument and return types: void*
void thread_increment(void* args){

    int res = pthread_barrier_wait(&barr);

    for (int i= 0; i<runs; i++){
        global_c ++;
    }
}

void thread_increment_semaphore(void* args){

    int res = pthread_barrier_wait(&barr);
    for (int i= 0; i<runs; i++){
        sem_wait(&c_mutex);
        global_c ++;
        sem_post(&c_mutex);
    }
}

void* dine_naive(void* args){

    int ind = *(int*)args;
    
    int res = pthread_barrier_wait(&barr);

    int leftFork = ind;
    int rightFork = (ind+1)%5;

    printf("philosopher %i grabbing fork %i\n", ind, leftFork);

    pthread_mutex_lock(&forks[leftFork]);

    printf("philosopher %i grabbing fork %i\n", ind, rightFork);
    pthread_mutex_lock(&forks[rightFork]);

    //eat

    pthread_mutex_unlock(&forks[leftFork]);
    pthread_mutex_unlock(&forks[rightFork]);

    printf("philosopher %i leaving\n", ind);

    return NULL;
}
void* dine_enlightened(void* args){

    int ind = *(int*)args;
    
    int res = pthread_barrier_wait(&barr);

    int leftFork = ind;
    int rightFork = (ind+1)%5;

    printf("philosopher %i grabbing fork %i\n", ind, rightFork);
    pthread_mutex_lock(&forks[rightFork]);

    printf("philosopher %i grabbing fork %i\n", ind, leftFork);
    pthread_mutex_lock(&forks[leftFork]);

    //eat

    pthread_mutex_unlock(&forks[leftFork]);
    pthread_mutex_unlock(&forks[rightFork]);

    printf("philosopher %i leaving\n", ind);

    return NULL;
}

void runParralel(void* func, int num){

    pthread_t threadHandles[num];

    for (long i = 0; i < num; i++)
    {
        pthread_create(&threadHandles[i], NULL, func, NULL);
    }

    for (long i = 0; i < num; i++)
    {
        pthread_join(threadHandles[i], NULL);
    }		
}



int main(int argc, char *argv[]) {
    int mode = atoi(argv[1]);

    pthread_t philosophers[5];
    int inds[5];

	switch (mode)
	{
	case 0:
        pthread_barrier_init(&barr, NULL, 2);
        runParralel(thread_increment, 2);

        printf("%i\n", global_c);
		break;
    case 1:
        pthread_barrier_init(&barr, NULL, 2);
        sem_init(&c_mutex, 0, 1);

        runParralel(thread_increment_semaphore, 2);

        printf("%i\n", global_c);
        break;
    case 2:
        pthread_barrier_init(&barr, NULL, 5);

        for(int i = 0; i<5; ++i) pthread_mutex_init(&forks[i], NULL);

        pthread_t philosophers[5];
        int inds[5];
        for (long i = 0; i < 5; i++){
            inds[i] = i;
            printf("starting philosopher %i\n", i);
            pthread_create(&philosophers[i], NULL, dine_naive, &inds[i]);
        }

        for (long i = 0; i < 5; i++)
            pthread_join(philosophers[i], NULL);
        break;
    case 3:
        pthread_barrier_init(&barr, NULL, 5);

        for(int i = 0; i<5; ++i) pthread_mutex_init(&forks[i], NULL);

        for (long i = 0; i < 4; i++){
            inds[i] = i;
            printf("starting philosopher %i\n", i);
            pthread_create(&philosophers[i], NULL, dine_naive, &inds[i]);
        }
        inds[4] = 4;
        printf("starting philosopher %i\n", 4);
        pthread_create(&philosophers[4], NULL, dine_enlightened, &inds[4]);

        for (long i = 0; i < 5; i++)
            pthread_join(philosophers[i], NULL);
        break;


	default:

	}


    //pthread_t threadHandle;

}
