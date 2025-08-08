#include<iostream>
#include<thread>
#include<functional>
using namespace std;

//without using lock
//this code will give wrong output
// so using lock variable to synchronize the threads
// void counterfunction(int &a) {
//     for(int i = 0; i < 100000; i++) {
//         a++;
//     }
// }

//using LOCK variable (try to synchronize the threads)
// but still it fail due to race condition
// it does not protect the shared resource properly(due to lack of atomicity)
// so the final value of 'a' may not be 200000
// this is because the increment operation is not atomic
// For example, a++ is not atomic—it involves reading, incrementing, and writing back, which can be interrupted by another thread.(due to race condition)
//An atomic operation is an operation that is performed as a single, indivisible step. This means it cannot be interrupted or observed in a partially completed state by other threads.
// To fix this, we can use atomic variables or mutexes to ensure that the increment operation is atomic and thread-safe.

int lock =0; 
void counterfunction(int &a) {
   
    for(int i = 0; i < 100000; i++) {
       while( lock != 0); // busy wait until lock is free
       lock =1; //acquire lock 
       //critical section
       a++;
       lock=0; // release lock
    }
}

int main() {
    int a = 0;
    thread t1(counterfunction, ref(a));
    thread t2(counterfunction, ref(a));
    t1.join();
    t2.join();
    cout << "Final value of a: " << a << endl;
}