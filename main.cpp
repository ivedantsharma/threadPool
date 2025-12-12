#include <iostream>
#include <chrono>
#include "ThreadPool.h"

// A simple function to simulate work
void exampleTask(int id) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "Task " << id << " completed.\n";
}

int main() {
    // Create 4 worker threads
    ThreadPool pool(4);

    std::cout << "Enqueuing 8 tasks..." << std::endl;

    // Submit 8 tasks
    for(int i = 0; i < 8; ++i) {
        pool.enqueue([i] {
            exampleTask(i);
        });
    }

    // Pool is destroyed here, waiting for tasks to finish
    return 0;
}