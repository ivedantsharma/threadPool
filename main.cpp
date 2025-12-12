#include <iostream>
#include <chrono>
#include "ThreadPool.h"

void heavyTask(int id) {
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Task " << id << " finished." << std::endl;
}

int main() {
    ThreadPool pool(2);

    std::cout << "Submitting tasks..." << std::endl;

    for(int i = 1; i <= 4; ++i) {
        pool.enqueue(1, [i] {
            heavyTask(i);
            std::cout << "Low Priority Task " << i << " executed." << std::endl;
        });
    }

    pool.enqueue(10, [] {
        heavyTask(99); 
        std::cout << "!!! HIGH PRIORITY TASK 99 EXECUTED !!!" << std::endl;
    });

    return 0;
}