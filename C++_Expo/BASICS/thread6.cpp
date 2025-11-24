/*
    Preventing deadlock
    Deadlock--> lock is never returned i.e None of our threads are able to make progress because they're blocked or not able to acquire a resource
    Solution: 
    `std::lock_guard`--> mutex wrapper -- it'll make sure that in the scope that it's in when it's destroyed using RAII. Then when the destructor for lock guard is called any of the mutaxes that are held, even if an exception's thrown will be released.

    `lock_guard`--> (-std=c++11)
    `scoped_lock`--> (-std=c++17)
*/
#include <iostream>
#include <thread>
#include <vector>

std::mutex gLock;
static int shared_value = 0;

void shared_value_increment() {
    std::lock_guard<std::mutex> lockGuard(gLock);
    try {
        shared_value = shared_value + 1;
    } catch (...){
        std::cout << "handle exception";
        return;
    }
}

int main() {
    std::vector<std::thread> threads;
    for (int i = 0; i < 1000; i++) {
        threads.push_back(std::thread(shared_value_increment));
    }

    for (int i = 0; i < 1000; i++) {
        threads[i].join();
    }

    std::cout << "Shared value: " << shared_value << std::endl;

    return 0;
}