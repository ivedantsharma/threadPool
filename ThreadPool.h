#ifndef THREAD_POOL_H
#define THREAD_POOL_H

// ... (includes remain the same) ...
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>
#include <memory>
#include <stdexcept>

class ThreadPool {
public:
    ThreadPool(size_t numThreads);
    ~ThreadPool();

    // ADDED: priority argument (default is 0/Low)
    template<class F, class... Args>
    auto enqueue(int priority, F&& f, Args&&... args) 
        -> std::future<typename std::invoke_result<F, Args...>::type>;

private:
    // 1. Define a wrapper for the task to hold priority
    struct Task {
        int priority;
        std::function<void()> func;

        // Operator overloading for priority_queue comparison
        // Note: priority_queue is a Max Heap, so the largest int is top priority.
        bool operator<(const Task& other) const {
            return priority < other.priority; 
        }
    };

    std::vector<std::thread> workers;

    // 2. Change queue to priority_queue
    std::priority_queue<Task> tasks; 
    
    std::mutex queueMutex;
    std::condition_variable condition;
    bool stop;
};

// ... (Template implementation below) ...

template<class F, class... Args>
auto ThreadPool::enqueue(int priority, F&& f, Args&&... args) 
    -> std::future<typename std::invoke_result<F, Args...>::type>
{
    using return_type = typename std::invoke_result<F, Args...>::type;

    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );
    
    std::future<return_type> res = task->get_future();

    {
        std::unique_lock<std::mutex> lock(queueMutex);

        if(stop)
            throw std::runtime_error("enqueue on stopped ThreadPool");

        // 3. Push the Task struct into the priority queue
        tasks.push({ priority, [task](){ (*task)(); } });
    }

    condition.notify_one();
    return res;
}

#endif