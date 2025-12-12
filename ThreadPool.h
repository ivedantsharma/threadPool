#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>

class ThreadPool {
public:
    // Constructor: Starts the worker threads
    ThreadPool(size_t numThreads);

    // Destructor: Stops all threads and cleans up
    ~ThreadPool();

    // Enqueue: Adds a task to the queue
    void enqueue(std::function<void()> task);

private:
    // The worker threads
    std::vector<std::thread> workers;

    // The task queue
    std::queue<std::function<void()>> tasks;

    // Synchronization primitives
    std::mutex queueMutex;
    std::condition_variable condition;

    // Flag to stop the pool
    bool stop;
};

#endif