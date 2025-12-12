#include "ThreadPool.h"

ThreadPool::ThreadPool(size_t numThreads) : stop(false) {
    for(size_t i = 0; i < numThreads; ++i) {
        workers.emplace_back([this] {
            while(true) {
                // We need to extract the function from the Task struct
                std::function<void()> task_func;

                {
                    std::unique_lock<std::mutex> lock(this->queueMutex);
                    
                    this->condition.wait(lock, [this]{
                        return this->stop || !this->tasks.empty();
                    });

                    if(this->stop && this->tasks.empty())
                        return;

                    // priority_queue uses top() to peek and pop() to remove
                    task_func = this->tasks.top().func; 
                    this->tasks.pop();
                }

                task_func();
            }
        });
    }
}
// ... (Destructor remains exactly the same) ...
ThreadPool::~ThreadPool() {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        stop = true;
    }
    condition.notify_all();
    for(std::thread &worker : workers) {
        worker.join();
    }
}