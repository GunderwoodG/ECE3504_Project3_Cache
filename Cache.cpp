#include "Cache.hpp"
#include <cmath> // For log2

Cache::Cache(int cacheSizeBytes, int blockSizeBytes, int associativity, bool writeBack)
    : cacheSizeBytes(cacheSizeBytes),
      blockSizeBytes(blockSizeBytes),
      associativity(associativity),
      writeBack(writeBack),
      hits(0),
      misses(0),
      bytesFromMemory(0),
      bytesToMemory(0),
      timestamp(0)
{
    numSets = (cacheSizeBytes / blockSizeBytes) / associativity; // Compute number of sets

    // Create sets
    sets.reserve(numSets); // Vector datatype 
    for (int i = 0; i < numSets; i++) {
        sets.emplace_back(associativity); // Construct CacheSet with associativity
    }
}

void Cache::access(uint32_t address, bool isWrite) {
    timestamp++;

    uint32_t index = extractIndex(address);
    uint32_t tag   = extractTag(address);

    CacheSet& set = sets[index];
    CacheBlock* block = set.findBlock(tag);

    if (block) {
        // For hit
        hits++; 
        set.updateLRU(block, timestamp); // Update LRU on access

        if (isWrite) { // Mark dirty if write-back, or write through to memory
            if (writeBack) {
                block->setDirty(true);
            } else {
                bytesToMemory += 4; // assumes 4-byte word write
            }
        }
        return;
    }

    // For miss
    misses++;

    CacheBlock* victim = set.getLRUVictim(); // Eviction may occur

    // If write-back AND victim is dirty, write it back
    if (writeBack && victim->valid && victim->dirty) {
        bytesToMemory += blockSizeBytes;
    }

    bytesFromMemory += blockSizeBytes; // Bring new block from memory
    CacheBlock* newBlock = set.insertBlock(tag, timestamp); // Insert new block

    if (isWrite) { // Mark dirty if write-back, or write through to memory
        if (writeBack) {
            newBlock->setDirty(true);
        } else {
            bytesToMemory += 4;
        }
    }
}

// Getters
uint64_t Cache::getHits() const { 
    return hits; 
}

uint64_t Cache::getMisses() const { 
    return misses; 
}

uint64_t Cache::getBytesFromMemory() const { 
    return bytesFromMemory; 
}

uint64_t Cache::getBytesToMemory() const { 
    return bytesToMemory; 
}

int Cache::getBlocksPerSet() const { 
    return associativity; 
}

uint32_t Cache::extractBlockOffset(uint32_t address) const {
    int offsetBits = std::log2(blockSizeBytes); // Number of bits for block offset
    return address & ((1 << offsetBits) - 1); // Mask to get block offset
}

uint32_t Cache::extractIndex(uint32_t address) const {
    int offsetBits = std::log2(blockSizeBytes); // Number of bits for block offset
    int indexBits  = std::log2(numSets); // Number of bits for index
    return (address >> offsetBits) & ((1 << indexBits) - 1); // Mask to get index
}

uint32_t Cache::extractTag(uint32_t address) const {
    int offsetBits = std::log2(blockSizeBytes); // Number of bits for block offset
    int indexBits  = std::log2(numSets); // Number of bits for index
    return address >> (offsetBits + indexBits); // Shift to get tag
}
