#include<pthread.h>
#include<stdio.h>
void* threadFun(void*arg){
      char* msg = (char*)arg;
      printf("hello from thread %s",msg);
}
int main(){
    pthread_t tid;
    char*msg = "it is";
    pthread_create(&tid,NULL,threadFun,msg);
    pthread_join(tid,NULL);
    printf("it is main thread");
    return 0;
}