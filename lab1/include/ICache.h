#ifndef ICACHE_H
#define ICACHE_H

class ICache {
public:
    virtual ~ICache() = default;

    virtual void put(int key, long long value) = 0;
    virtual long long get(int key) = 0;

    long long operator[](int key) {
        return get(key);
    }
};

#endif