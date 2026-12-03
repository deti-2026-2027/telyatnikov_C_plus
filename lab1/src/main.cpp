#include "Fibonacci.h"
#include "LFUCache.h"
#include "LRUCache.h"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>

void calculate(ICache& cache) {
    Fibonacci fibonacci(cache);
    std::cout << "Enter n (0-92):\n";

    int n;
    while (std::cin >> n) {
        try {
            std::cout << fibonacci.calculate(n) << '\n';
        }
        catch (const std::out_of_range& error) {
            std::cout << error.what() << '\n';
        }
    }
}

int main() {
    std::cout << "Choose cache (1 = LRU, 2 = LFU):\n";

    std::string choice;
    if (!(std::cin >> choice)) {
        return 0;
    }

    std::cout << "Enter TTL in seconds (0 = disabled):\n";

    int ttlSeconds;
    if (!(std::cin >> ttlSeconds) || ttlSeconds < 0) {
        return 0;
    }

    std::chrono::seconds ttl{ttlSeconds};

    if (choice == "1") {
        LRUCache cache(68, ttl);
        calculate(cache);
    }
    else if (choice == "2") {
        LFUCache cache(68, ttl);
        calculate(cache);
    }
    else {
        std::cerr << "Enter 1 or 2\n";
        return 1;
    }
}