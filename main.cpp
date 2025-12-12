#include <iostream>
#include <vector>
#include <chrono>
#include "ThreadPool.h"

// A task that actually returns a value (no console printing to avoid mess)
int square(int x) {
    std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Simulate calculation time
    return x * x;
}

int main() {
    ThreadPool pool(4);
    
    // A vector to hold the "futures" (the promises of a result)
    std::vector<std::future<int>> results;

    std::cout << "Submitting 8 square calculation tasks..." << std::endl;

    for(int i = 0; i < 8; ++i) {
        // enqueue now returns a std::future<int>
        results.emplace_back(
            pool.enqueue(square, i)
        );
    }

    std::cout << "Waiting for results..." << std::endl;

    // Retrieve the results
    for(size_t i = 0; i < results.size(); ++i) {
        // .get() will block until the result is ready
        std::cout << "Task " << i << " result: " << results[i].get() << std::endl;
    }

    return 0;
}