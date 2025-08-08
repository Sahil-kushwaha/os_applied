// A semaphore is an integer-based synchronization primitive that controls access to a shared resource.
// int sem_init(sem_t *sem, int pshared, unsigned int value); signature

#include<stdio.h>
#include<pthread.h>
#include<unistd.h>
#include<semaphore.h>

#define THREADS 5
sem_t sem;
int a=0;
void* worker(void* arg){
   int id = (int)(long)arg;
   sem_wait(&sem); // Decrement (lock) the semaphore (if sem is 0 then thread has been block till sem_post() call)
    printf("Thread %d is enter\n",id);
    sleep(2); // access critical section / here simulate critical section
   sem_post(&sem);
}

int main(){
    pthread_t thd[THREADS];
    sem_init(&sem ,0,1);
    for(int i=0;i<THREADS ; i++){
         pthread_create(&thd[i],NULL,worker,(void*)(long)i);
    }
    for(int i=0;i<THREADS ; i++){
         pthread_join(thd[i],NULL);
    }
    sem_destroy(&sem);
   return 0;
}