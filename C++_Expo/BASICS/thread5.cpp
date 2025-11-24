/*
    Preventing Data Races
    Solution: `std::mutex`
    mutex stands for *mutual exclusion* --> You have mutually exclusive access i.e. One person or entity has exclusive access to some resource
*/
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

std::mutex gLock;
static int shared_value = 0; // static makes accesible only in this cpp file (but is globally accessible to all our threads)

void shared_value_increment() {
    gLock.lock();
    shared_value = shared_value + 1;
    gLock.unlock();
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