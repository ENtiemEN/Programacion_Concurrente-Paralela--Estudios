/*
    Thread with a lambda function in c++
    Obseravations:
    - The copy constructor is deleted; threads are not copyable.
*/
#include <iostream>
#include <thread>

int main() {
    auto lambda=[](int x) {
        std::cout << "Hello from thread!" << std::endl;
        std::cout << "Argument passed in: " << x << std::endl;
    };

    std::thread myThread(lambda, 100);
    myThread.join();

    std::cout << "hello from my main thread" << std::endl;

    return 0;
}