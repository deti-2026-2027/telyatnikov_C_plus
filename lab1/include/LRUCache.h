#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include "ICache.h"
#include <list>
#include <unordered_map>
#include <chrono>


class LRUCache : public ICache {
public:
    explicit LRUCache(int capacity = 68, std::chrono::seconds ttl = std::chrono::seconds{0});

    void put(int key, long long value) override;
    long long get(int key) override;

private:
    using Clock = std::chrono::steady_clock;

    int capacity;
    std::chrono::seconds ttl;

    struct Entry {
        int key;
        long long value;
        Clock::time_point time;
    };
    
    std::list<Entry> list;
    std::unordered_map<int, std::list<Entry>::iterator> map;
};

#endif