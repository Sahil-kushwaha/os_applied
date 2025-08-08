//Peterson’s Solution is a classical software algorithm for achieving mutual exclusion between two processes/threads using only shared memory (no hardware support like mutex or semaphores).

// processes[2] = {0, 0}; // boolean refers to which process intent to enter critical section
// turn = 0;     // whose turn is it
// OPTIMIZATION:
// Modern compilers and CPUs can reorder instructions or cache variables in ways that might break Peterson's algorithm.hence use atomic class for smooth atomic operation
// CONS:
// busy wait problem (it is solve by condition variable)

#include<iostream>
#include<thread>
using namespace std;

int flag[2]={0,0};
int turn =0;
void enter_section(int process){
       int other = 1-process;
       flag[process]=1; //interested;
       turn = other;  // let other run if it also interested
       while(flag[other]==1 && turn==other);
}
void leave_section(int process){
      flag[process]=0;
}
int a =0;

class threadObject{
    public:
    void operator()(int process){
        for(int i=0 ;i<1000000;i++){
             enter_section(process);
              a++;
             leave_section(process);
        }

    }

};
int main(){
threadObject obj;

thread t1(obj,0);
thread t2(obj,1);
t1.join();
t2.join();
cout<<"final value of a: "<<a<<endl;
}
