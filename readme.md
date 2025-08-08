# To acheive mutual exclusion and synchronization in mulithreaded following option used

``` 
 NOTE
 - implementation of coding in c++ and c both 
 - old c++ not recoginez ,thread ,mutex,semaphore use c++11
``` 

- lock variable
- turn and wait
- peterson's solution combination of both above[limited to 2 process only,also pron to busy wait]
- mutexes
- semaphores
- conditional variable

### What Does condition_variable Fix?

A `std::condition_variable` (cv) solves these problems by:

- Allowing threads to wait efficiently (without busy-waiting).
- Automatically releasing the mutex while waiting (so other threads can proceed).
- Waking up threads only when needed (when `notify_one()` or `notify_all()` is called).'
