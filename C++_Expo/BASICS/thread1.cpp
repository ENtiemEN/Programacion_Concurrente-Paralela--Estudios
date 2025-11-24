/*
    Launch a single thread, and tell the main thread to wait for my task to be finished.
*/
#include <iostream>
#include <thread>

void test(int x) {
    std::cout << "Hello from thread!" << std::endl;
    std::cout << "Argument passed in: " << x << std::endl;
}

int main() {
    // Create a new thread and pass one parameter
    std::thread myThread(&test, 100);
    myThread.join(); // Join with the main thread i.e main thread wait until myThread finishes before executing further.

    // Continue executing the main thread
    std::cout << "hello from my main thread" << std::endl;

    return 0;
}