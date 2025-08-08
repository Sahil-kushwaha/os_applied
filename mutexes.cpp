#include <iostream>
#include <mutex>
#include<thread>
using namespace std;

mutex mtx;

void counterfunction(int &a) {
    for(int i = 0; i < 100000; i++) {
        mtx.lock();
        a++;
        mtx.unlock();
    }
}

// or safer with std::lock_guard
// void counterfunction(int &a) {
//     for(int i = 0; i < 100000; i++) {
//         std::lock_guard<std::mutex> guard(mtx);
//         a++;
//     }
// }

int main(){
int a =0;
thread t1(counterfunction,ref(a));
thread t2(counterfunction,ref(a));
t1.join();
t2.join();
cout<<"final ans:"<<a<<endl;
return 0;
}

// A mutex (short for mutual exclusion) is a synchronization primitive used to protect shared resources from being accessed by multiple threads at the same time. It acts like a lock:
// std::mutex uses OS-level atomic operations to guarantee mutual exclusion.
// When a thread locks a mutex, other threads trying to lock it will wait until it is unlocked.
// Only one thread can hold the mutex at a time, ensuring exclusive access to the protected code (critical section).

// # USE of lock_guard
// std::lock_guard is safe because it automatically locks a mutex when created and unlocks it when destroyed (when it goes out of scope). This ensures:
// The mutex is always released, even if an exception occurs or the function returns early.
// You don’t forget to unlock the mutex, preventing deadlocks.