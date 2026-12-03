#include "LRUCache.h"
#include "Fibonacci.h"

#include <gtest/gtest.h>
#include <chrono>
#include <stdexcept>
#include <thread>

using namespace std::chrono_literals;

// базовое вытеснение лру без ттл
TEST(LRUCacheTest, EvictsLeastRecentlyUsed) {
    LRUCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    ASSERT_EQ(cache[1], 10);
    cache.put(3, 30);
    EXPECT_EQ(cache[2], -1);
    EXPECT_EQ(cache[1], 10);
}

// промах и запись, 0 просто значение
TEST(LRUCacheTest, StoresAndUpdatesValue) {
    LRUCache cache(2);
    EXPECT_EQ(cache[1], -1);
    cache.put(1, 0);
    EXPECT_EQ(cache[1], 0);
    cache.put(1, 15);
    EXPECT_EQ(cache[1], 15);
}

// ттл не звависит от чтения
TEST(LRUCacheTest, ReadingDoesNotResetTtl) {
    LRUCache cache(2, 1s);
    cache.put(1, 10);
    auto inserted = std::chrono::steady_clock::now();

    ASSERT_EQ(cache[1], 10);
    std::this_thread::sleep_until(inserted + 500ms);
    ASSERT_EQ(cache[1], 10);
    std::this_thread::sleep_until(inserted + 1100ms);
    EXPECT_EQ(cache[1], -1);
}

// просроченный ключ вытесняется раньше действующего
TEST(LRUCacheTest, EvictsExpiredEntryFirst) {
    LRUCache cache(2, 2s);
    cache.put(1, 10);
    auto inserted = std::chrono::steady_clock::now();
    std::this_thread::sleep_until(inserted + 1s);
    cache.put(2, 20);
    ASSERT_EQ(cache[1], 10);

    std::this_thread::sleep_until(inserted + 2100ms);
    cache.put(3, 30);
    EXPECT_EQ(cache[1], -1);
    EXPECT_EQ(cache[2], 20);
}

// если уже вычислили, то значение берется из кэша, а не вычисляется заново
TEST(FibonacciTest, StoresAndUsesCachedResult) {
    LRUCache cache;
    Fibonacci fibonacci(cache);
    EXPECT_EQ(fibonacci.calculate(10), 55);
    ASSERT_EQ(cache[10], 55);
    cache.put(10, 123);
    EXPECT_EQ(fibonacci.calculate(10), 123);
}

//  начальные значения, макс значение и диапазон
TEST(FibonacciTest, HandlesRangeBoundaries) {
    LRUCache cache;
    Fibonacci fibonacci(cache);
    EXPECT_EQ(fibonacci.calculate(0), 0);
    EXPECT_EQ(fibonacci.calculate(1), 1);
    EXPECT_EQ(fibonacci.calculate(92), 7540113804746346429LL);
    EXPECT_THROW(fibonacci.calculate(-1), std::out_of_range);
    EXPECT_THROW(fibonacci.calculate(93), std::out_of_range);
}
