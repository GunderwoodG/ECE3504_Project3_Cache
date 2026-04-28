// CacheBlock.hpp - 4/28/2026 - gunderwood
// Represents single cache block from assignment instructions

#ifndef CACHEBLOCK_HPP
#define CACHEBLOCK_HPP

#include <cstdint> // For uint32_t and uint64_t

class CacheBlock {
public: 
    // All data to be public for access by CacheSet & easy read
    bool valid;
    bool dirty;
    uint32_t tag;
    uint64_t lastUsed; // For LRU; using std::chrono

    CacheBlock(); // Constructor

    void updateLRU(uint64_t timestamp); // Mark block recently used
    void setDirty(bool value); // Mark block dirty (write-back only)
};

#endif // CACHEBLOCK_H
