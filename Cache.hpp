// Cache.hpp - 4/28/2026 - gunderwood
// Main cache class, contains multiple CacheSets and handels accesses
// number of sets = (cache size) / (block size * associativity)
#ifndef CACHE_HPP
#define CACHE_HPP

#include <vector>
#include <cstdint>
#include "CacheSet.hpp"

class Cache {
public:
    Cache(int cacheSizeBytes, int blockSizeBytes, int associativity, bool writeBack);

    void access(uint32_t address, bool isWrite); // Perform a read or write access

    // Getters
    uint64_t getHits() const;
    uint64_t getMisses() const;
    uint64_t getBytesFromMemory() const;
    uint64_t getBytesToMemory() const;

    int getBlocksPerSet() const; // Number of blocks per set (associativity)

private:
    // Configuration
    int cacheSizeBytes;
    int blockSizeBytes;
    int associativity;
    bool writeBack;

    int numSets;
    std::vector<CacheSet> sets; // Vector datatype for sets, easy access and dynamic sizing

    // Stats - accessed by getters, updated on access
    uint64_t hits;
    uint64_t misses;
    uint64_t bytesFromMemory;
    uint64_t bytesToMemory;

    // Time for LRU
    uint64_t timestamp;

    // Helpers
    uint32_t extractTag(uint32_t address) const;
    uint32_t extractIndex(uint32_t address) const;
    uint32_t extractBlockOffset(uint32_t address) const;
};

#endif // CACHE_HPP
