#include "ThreadPool.h"
#include <iostream>

ThreadPool::ThreadPool(size_t numThreads) : stop(false) {
    for(size_t i = 0; i < numThreads; ++i) {
        workers.emplace_back([this, i] {
            
            // Pinning thread
            #ifdef __linux__
                cpu_set_t cpuset;
                CPU_ZERO(&cpuset);
                CPU_SET(i % std::thread::hardware_concurrency(), &cpuset);
                
                int rc = pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);
                if (rc != 0) {
                    std::cerr << "Error calling pthread_setaffinity_np: " << rc << "\n";
                }
            #endif

            while(true) {
                std::function<void()> task_func;

                {
                    std::unique_lock<std::mutex> lock(this->queueMutex);
                    
                    this->condition.wait(lock, [this]{
                        return this->stop || !this->tasks.empty();
                    });

                    if(this->stop && this->tasks.empty())
                        return;

                    task_func = this->tasks.top().func;
                    this->tasks.pop();
                }

                task_func();
            }
        });
    }
}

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