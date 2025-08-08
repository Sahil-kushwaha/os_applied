#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<queue>
using namespace std;

mutex mtx2;
#define BUFFER_SIZE 10 

queue<int>buffer;

class semaphore{
    private:
     int count=1;
     std::mutex mtx;
     std::condition_variable cv;
    public:
   
    semaphore(int count){
        this->count=count;
    }
    void acquire(){
          unique_lock<mutex>lock(mtx);
          while(count<=0){
            cv.wait(lock);
          }
          count--;
       }
       void release(){
           lock_guard<mutex> lock(mtx);
           count++;
           cv.notify_one();
        }
    };
    
semaphore filled_slot(0);
semaphore empty_slot(BUFFER_SIZE);

void consumerFun(){
   filled_slot.acquire(); // wait if there are no filled slots
   int value;
   lock_guard<mutex> lock(mtx2);
   value= buffer.front();
   buffer.pop();
   cout<<"consuming "<<value<< endl;
   cout<<"Buffer size after consuming "<<buffer.size()<<endl<<endl;
   empty_slot.release();
} 
void producerFun(int value){
     empty_slot.acquire(); // if it does notempty producer wait

     lock_guard<mutex> lock(mtx2);
     buffer.push(value);
     cout<<"producing "<<value<<endl;
     cout<<"Buffer size after producing "<< buffer.size()<<endl;

     filled_slot.release();
}

int main(){
 thread producerThread([]{
     for(int i=0 ; i<=20 ; i++){
         producerFun(i);
     }
 });
 thread consumerThread([]{
     for(int i=0 ; i<=20 ; i++){
         consumerFun();
     }
 });
 

}

// #Why Not Use Raw mutex.lock()/unlock()?
// ❌ Error-prone (forgetting unlock() causes deadlocks).
// ❌ Not exception-safe (if an exception occurs, mutex stays locked).
// ✅ RAII wrappers (lock_guard, unique_lock) solve this by ensuring the mutex is always unlocked when the object goes out of scope.

// # lock_guard and unique_lock
// std::lock_guard: Simple, lightweight, for basic scoped locking.

// std::unique_lock: Flexible, supports manual control and condition variables.

// Both are from <mutex> (C++11+).

// Prefer RAII wrappers over raw lock()/unlock() for safety.

// Which One Should You Use?
// Default choice: std::lock_guard (if you just need scoped locking).

// Advanced cases: std::unique_lock (if you need condition variables or manual control).