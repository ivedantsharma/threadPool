#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>   // <--- Added for std::future
#include <memory>   // <--- Added for std::make_shared
#include <stdexcept>

class ThreadPool {
public:
    ThreadPool(size_t numThreads);
    ~ThreadPool();

    // Template function to submit tasks
    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args) 
        -> std::future<typename std::invoke_result<F, Args...>::type>;

private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    
    std::mutex queueMutex;
    std::condition_variable condition;
    bool stop;
};

// --------------------------------------------------------------------------
// Template Implementation (Must be in header)
// --------------------------------------------------------------------------

template<class F, class... Args>
auto ThreadPool::enqueue(F&& f, Args&&... args) 
    -> std::future<typename std::invoke_result<F, Args...>::type>
{
    // The return type of the function f
    using return_type = typename std::invoke_result<F, Args...>::type;

    // Wrap the task in a packaged_task so we can get a future from it
    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );
    
    // Get the future result
    std::future<return_type> res = task->get_future();

    {
        std::unique_lock<std::mutex> lock(queueMutex);

        if(stop)
            throw std::runtime_error("enqueue on stopped ThreadPool");

        // Add the task to the queue
        // We wrap it in a void lambda because our queue is strictly queue<function<void()>>
        tasks.emplace([task](){ (*task)(); });
    }

    condition.notify_one();
    return res;
}

#endif