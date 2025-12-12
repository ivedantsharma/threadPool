# High-Performance Thread Pool (C++17)

Hi there! 👋 This is a project I built to deeply understand **concurrency**, **operating systems**, and **low-latency systems design**.

As a final year CSE student aiming for roles in High-Frequency Trading (HFT) and Quant firms, I realized that just knowing "how to code" isn't enough. I needed to understand how code interacts with the hardware. This Thread Pool is my attempt at building a robust system that manages tasks efficiently using modern C++ concepts.

## 🎯 Why I Built This?

In most college projects, we just spawn a thread for every task. But in the real world (and especially in trading systems), creating and destroying threads is too expensive (slow).

I wanted to solve two main problems:

1. **Reuse Threads:** Instead of creating new threads, I keep a fixed number of workers alive to save startup time.
2. **Prioritize Tasks:** In real systems, some tasks (like market data updates) are more important than others (like logging). Standard queues don't handle this, so I built a priority system.

## ⚡ Key Features (The Cool Stuff)

### 1. Priority-Based Scheduling

I replaced the standard queue with a `std::priority_queue`. This means I can tag a task as "High Priority," and it will literally cut the line and get executed before older, lower-priority tasks.

### 2. CPU Affinity (Thread Pinning)

_This was the most interesting part for me._ I learned that if the OS moves a thread from Core 1 to Core 2, the CPU cache gets invalidated (Cache Miss), which causes latency spikes. To fix this, I used Linux's `pthread_setaffinity_np` to **pin** each worker thread to a specific CPU core. This keeps the cache "hot" and performance consistent.

### 3. Modern C++ Features

I didn't want to use old C-style pointers. I used C++17 features:

- **`std::future` & `std::packaged_task`:** To get return values back from the background threads.
- **Templates:** So the pool can accept _any_ function with _any_ arguments.
- **RAII:** Using `std::unique_lock` to make sure I never forget to unlock a mutex (and avoid deadlocks!).

## 🛠️ How It Works

The architecture is a classic **Producer-Consumer** model:

1. **The Manager (Me/Main Thread):** I submit tasks using `pool.enqueue(priority, function)`.
2. **The Queue:** Holds the tasks. It's protected by a `mutex` so multiple threads don't fight over data.
3. **The Workers:** A fixed team of threads (usually equal to the number of CPU cores). They sleep when there is no work (using `condition_variable`) to save CPU power, and wake up instantly when a new task arrives.

## 💻 How to Run It

I used **CMake** to make building easy. You need a Linux/Unix environment (or WSL on Windows) for the CPU affinity features to work.

**Step 1: Build**

```bash
mkdir build
cd build
cmake ..
make
```

**Step 2: Run**

```bash
./threadpool_test
```

## Example Usage

Here is how simple it is to use in main.cpp:

```bash
// Create a pool with 4 worker threads
ThreadPool pool(4);

// Submit a LOW priority task (Priority 0) that returns a value
auto result = pool.enqueue(0, [](int x) {
return x \* x;
}, 10);

// Submit a HIGH priority task (Priority 10)
// This will likely run before other waiting tasks!
pool.enqueue(10, [] {
std::cout << "⚠️ Critical Task Executed Immediately!" << std::endl;
});

std::cout << "Result: " << result.get() << std::endl; // Prints 100
```

## What I Learned

Building this taught me that latency isn't just about code speed, it's about hardware management. Handling race conditions, avoiding deadlocks, and figuring out how to pin threads to cores gave me a much better appreciation for what goes on under the hood of a computer.
