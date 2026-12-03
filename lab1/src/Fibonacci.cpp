#include "Fibonacci.h"

#include <stdexcept>

Fibonacci::Fibonacci(ICache& cache): current_cache(cache) {}

long long Fibonacci::calculate(int n) {
    if (n < 0 || n > 92) {
        throw std::out_of_range("n must be in [0, 92]");
    }

    long long value = current_cache[n];
    if (value != -1) {
        return value;
    }

    long long result;
    if (n >= 2) {
        long long a = 0;
        long long b = 1;

        for (int i = 2; i <= n; ++i) {
            long long c = a + b;
            a = b;
            b = c;
        }
        result = b;
    }
    else {
        result = n;
    }

    current_cache.put(n, result);
    return result;
}
