# Thread Pool (C++)

A fixed-size thread pool: N worker threads are spawned once and reused to execute
tasks pulled from a shared queue, avoiding the overhead of creating/destroying
threads per task.

## How it works
- `ThreadPool(n)` spawns `n` worker threads, each looping and waiting on a condition variable.
- `enqueue(f, args...)` pushes a task onto a shared queue and returns a `std::future` for its result.
- A `std::mutex` protects the queue from concurrent access; a `std::condition_variable`
  wakes idle threads when new work arrives (no busy-waiting).
- The destructor sets a `stop` flag, wakes all threads, and joins them for clean shutdown.

## Build & Run
```
g++ -std=c++17 -pthread main.cpp -o threadpool_demo
./threadpool_demo
```

## Example
`main.cpp` submits 8 `square(x)` tasks (each with an artificial 200ms delay) to a
pool of 4 threads and prints the results, demonstrating concurrent execution via futures.
