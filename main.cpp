#include <iostream>
#include <chrono>
#include "ThreadPool.h"

void heavyTask(int id) {
    // Simulate heavy work to keep threads busy
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Task " << id << " finished." << std::endl;
}

int main() {
    // Only 2 threads, but we will submit many tasks
    ThreadPool pool(2);

    std::cout << "Submitting tasks..." << std::endl;

    // 1. Fill the pool with low priority tasks (Priority 1)
    for(int i = 1; i <= 4; ++i) {
        pool.enqueue(1, [i] {
            heavyTask(i);
            std::cout << "Low Priority Task " << i << " executed." << std::endl;
        });
    }

    // 2. Submit a HIGH priority task (Priority 10)
    // Even though this is submitted LAST, it should be executed as soon as a thread frees up
    // likely BEFORE the later low-priority tasks.
    pool.enqueue(10, [] {
        heavyTask(99); 
        std::cout << "!!! HIGH PRIORITY TASK 99 EXECUTED !!!" << std::endl;
    });

    return 0;
}