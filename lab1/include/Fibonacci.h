#ifndef FIBONACCI_H
#define FIBONACCI_H

#include "ICache.h"

class Fibonacci {
public:
    explicit Fibonacci(ICache& cache);
    long long calculate(int n);

private:
    ICache& current_cache;
};

#endif