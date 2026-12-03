#ifndef LFU_CACHE_H
#define LFU_CACHE_H

#include "ICache.h"
#include <set>
#include <tuple>
#include <unordered_map>
#include <chrono>

class LFUCache : public ICache {
public:
    explicit LFUCache(int capacity = 68, std::chrono::seconds ttl = std::chrono::seconds{0});

    void put(int key, long long value) override;
    long long get(int key) override;

private:
    using Clock = std::chrono::steady_clock;

    int capacity;
    std::chrono::seconds ttl;
    int accessCount = 0;

    struct Entry {
        long long value;
        int cnt;
        int lastAccess;
        Clock::time_point time;
    };

    std::unordered_map<int, Entry> map;
    std::set<std::tuple<int, int, int>> order; // частота, последний доступ, ключ
    //через set получилось log(n), хотя можно было за O(1), если критично, переделаю
};

#endif
