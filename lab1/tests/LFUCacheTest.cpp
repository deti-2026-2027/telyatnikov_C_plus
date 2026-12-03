#include "LFUCache.h"

#include <gtest/gtest.h>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

// работа лфу без ттл, вытеснение по частоте и по последнему аксесу при прочих равных
TEST(LFUCacheTest, EvictsByFrequencyThenByAge) {
    LFUCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    ASSERT_EQ(cache[1], 10);
    ASSERT_EQ(cache[1], 10);
    ASSERT_EQ(cache[2], 20);
    cache.put(3, 30);
    EXPECT_EQ(cache[2], -1);

    ASSERT_EQ(cache[3], 30);
    ASSERT_EQ(cache[3], 30);
    cache.put(4, 40);
    EXPECT_EQ(cache[1], -1);
    EXPECT_EQ(cache[3], 30);
}

// промах и запись, 0 просто значение
TEST(LFUCacheTest, StoresAndUpdatesValue) {
    LFUCache cache(2);
    EXPECT_EQ(cache[1], -1);
    cache.put(1, 0);
    EXPECT_EQ(cache[1], 0);
    cache.put(1, 15);
    EXPECT_EQ(cache[1], 15);
}

// ттл не звависит от чтения
TEST(LFUCacheTest, ReadingDoesNotResetTtl) {
    LFUCache cache(2, 1s);
    cache.put(1, 10);
    auto inserted = std::chrono::steady_clock::now();

    ASSERT_EQ(cache[1], 10);
    std::this_thread::sleep_until(inserted + 500ms);
    ASSERT_EQ(cache[1], 10);
    std::this_thread::sleep_until(inserted + 1100ms);
    EXPECT_EQ(cache[1], -1);
}

// просроченный ключ вытесняется раньше действующего
TEST(LFUCacheTest, EvictsExpiredEntryFirst) {
    LFUCache cache(2, 2s);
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
