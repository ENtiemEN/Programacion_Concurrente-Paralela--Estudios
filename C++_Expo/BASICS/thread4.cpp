/*
    `std::jthread` -std=c++20
    Member function
    (constructor)
    (destructor) obs--> is using a concept known as RAII (Resource Acquisition Is Initialization). During the destruction of the jthread it'll actually make sure that it's joined with the current calling thread.
*/
#include <iostream>
#include <thread>
#include <vector>

int main() {
    auto lambda=[](int x) {
        std::cout << "Hello from thread " << std::this_thread::get_id() << std::endl;
        std::cout << "Argument passed in: " << x << std::endl;
    };

    std::vector<std::jthread> jthreads;
    for (int i = 0; i < 10; i++) {
        jthreads.push_back(std::jthread(lambda, i));
    }

    // for (int i = 0; i < 10; i++) {
    //     threads[i].join();
    // }

    std::cout << "hello from my main thread" << std::endl;

    return 0;
}