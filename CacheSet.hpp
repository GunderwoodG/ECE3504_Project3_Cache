// CacheSet.hpp - 4/28/2026 - gunderwood
// Represents set in the cache, contains multiple CacheBlocks

#ifndef CACHESET_HPP
#define CACHESET_HPP

#include <vector> 
#include <cstdint>
#include "CacheBlock.hpp"

class CacheSet {
public:
    explicit CacheSet(int associativity);

    CacheBlock* findBlock(uint32_t tag); // Find block with given tag
    CacheBlock* getLRUVictim(); // Choose "victim" block using LRU; https://en.wikipedia.org/wiki/Victim_cache
    CacheBlock* insertBlock(uint32_t tag, uint64_t timestamp); // Insert new block, may evict old one

    void updateLRU(CacheBlock* block, uint64_t timestamp); // Update LRU on access
    std::vector<CacheBlock>& getBlocks(); // Access underlying blocks, for write-back checks

private:
    std::vector<CacheBlock> blocks; // Private - uses getter for access by Cache, checks dirty bits on eviction
};

#endif // CACHESET_HPP
