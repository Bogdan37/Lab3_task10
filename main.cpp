#include <iostream>
#include <vector>
#include <thread>
#include "worker.h"
#include "config.h"

int main() {
    std::ios_base::sync_with_stdio(false);

    std::cout << "Calculation started.\n";

    std::vector<std::thread> threads;
    threads.reserve(NT);


    for (int i = 0; i < NT; ++i) {
        threads.emplace_back(worker_routine);
    }

    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    std::cout << "Calculation finished.\n";

    return 0;
}