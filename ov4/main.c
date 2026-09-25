#include <pthread.h>

long global_c;

pthread_barrier_t barr;



// Note the argument and return types: void*
void* fn(void* args){
    int res = pthread_barrier_wait(&barr);
    if(res == PTHREAD_BARRIER_SERIAL_THREAD) {
        // this is the unique "serial thread"; you can e.g. combine some results here
    } else if(res != 0) {
        // error occurred
    } else {
        // non-serial thread released
    }
}


int main() {
    pthread_t threadHandle;
    long local_c;

    int nthreads = 5;
    pthread_barrier_init(&barr, NULL, nthreads);

    
    pthread_create(&threadHandle, NULL, fn, NULL);    
    pthread_join(threadHandle, NULL);
}
