#include "LFUCache.h"

LFUCache::LFUCache(int cap, std::chrono::seconds ttl) {
    capacity = cap;
    this->ttl = ttl;
}

void LFUCache::put(int key, long long value) {
    if (capacity <= 0) {
        return;
    }

    auto now = Clock::now();
    auto time = ttl.count() > 0 ? now + ttl : Clock::time_point::max();

    auto iterator = map.find(key);
    if (iterator != map.end()) {
        Entry& entry = iterator->second;
        order.emplace(entry.cnt + 1, accessCount + 1, key);
        order.erase({entry.cnt, entry.lastAccess, key});
        ++entry.cnt;
        entry.lastAccess = ++accessCount;
        entry.value = value;
        entry.time = time;
        return;
    }

    if (map.size() >= capacity) {
        auto leastUsed = order.begin();

        if (ttl.count() > 0) {
            for (const auto& item : map) {
                const Entry& entry = item.second;
                if (now >= entry.time) {
                    leastUsed = order.find({entry.cnt, entry.lastAccess, item.first});
                    break;
                }
            }
        }

        map.erase(std::get<2>(*leastUsed));
        order.erase(leastUsed);
    }

    int lastAccess = ++accessCount;
    order.emplace(1, lastAccess, key);
    map.emplace(key, Entry{value, 1, lastAccess, time});
}

long long LFUCache::get(int key) {
    auto iterator = map.find(key);
    if (iterator == map.end()) {
        return -1;
    }

    Entry& entry = iterator->second;
    
    if (Clock::now() >= entry.time) {
        order.erase({entry.cnt, entry.lastAccess, key});
        map.erase(iterator);
        return -1;
    }

    int cnt = entry.cnt + 1;
    int lastAccess = accessCount + 1;
    order.emplace(cnt, lastAccess, key);
    order.erase({entry.cnt, entry.lastAccess, key});

    entry.cnt = cnt;
    entry.lastAccess = lastAccess;
    accessCount = lastAccess;
    return iterator->second.value;
}