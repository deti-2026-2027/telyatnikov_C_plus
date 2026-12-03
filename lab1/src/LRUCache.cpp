#include "LRUCache.h"

LRUCache::LRUCache(int cap, std::chrono::seconds ttl) {
    capacity = cap;
    this->ttl = ttl;
}

void LRUCache::put(int key, long long value) {
    if (capacity <= 0) {
        return;
    }
    
    if (map.find(key) != map.end()) {
        list.erase(map[key]);
    }
    
    else if (list.size() >= capacity) {
        auto deleteme = list.end();
        --deleteme;

        if (ttl.count() >0) {
            auto now = Clock::now();
            for (auto i = list.begin(); i != list.end(); ++i) {
                if (now >= i->time) {
                    deleteme = i;
                    break;
                }
            }
        }

        map.erase(deleteme->key);
        list.erase(deleteme);
    }
    
    auto time = ttl.count() > 0 ? Clock::now() + ttl : Clock::time_point::max();
    
    list.emplace_front(Entry{key, value, time});
    map[key] = list.begin();
}

long long LRUCache::get(int key) {
    auto iterator = map.find(key);
    if (iterator == map.end()) {
        return -1;
    }

    auto entry = iterator->second;
    if (Clock::now() >= entry->time) {
        map.erase(iterator);
        list.erase(entry);
        return -1;
    }

    list.splice(list.begin(), list, entry);
    return entry->value;
}