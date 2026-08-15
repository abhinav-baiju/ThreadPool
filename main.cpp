#include <iostream>
#include <chrono>
#include <vector>
#include "ThreadPool.h"

int square(int x) {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    return x * x;
}

int main() {
    ThreadPool pool(4);
    std::vector<std::future<int>> results;

    // submit 8 tasks to 4 worker threads
    for (int i = 1; i <= 8; ++i) {
        results.push_back(pool.enqueue(square, i));
    }

    for (auto& r : results) {
        std::cout << r.get() << " ";
    }
    std::cout << std::endl;

    return 0;
}
