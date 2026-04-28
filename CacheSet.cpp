#include "CacheSet.hpp"
#include <limits> // For numeric_limits

CacheSet::CacheSet(int associativity) : blocks(associativity) {} // Create N CacheBlocks

CacheBlock* CacheSet::findBlock(uint32_t tag) {
    for (auto& block : blocks) {
        if (block.valid && block.tag == tag) {
            return &block; // Found matching block
        }
    }
    return nullptr; // Not found
}

CacheBlock* CacheSet::getLRUVictim() {
    CacheBlock* victim = nullptr; // Start with no victim
    uint64_t oldest = std::numeric_limits<uint64_t>::max(); // Oldest time starts at max

    for (auto& block : blocks) {
        if (!block.valid) {
            return &block; // Empty block first choice
        }
        if (block.lastUsed < oldest) { // Check if older than current victim
            oldest = block.lastUsed;
            victim = &block;
        }
    }
    return victim;
}

CacheBlock* CacheSet::insertBlock(uint32_t tag, uint64_t timestamp) {
    CacheBlock* block = getLRUVictim(); // Get victim block (may be empty or LRU)

    // Replace or fill
    block->valid = true;
    block->dirty = false;
    block->tag = tag;
    block->lastUsed = timestamp;

    return block; // Return pointer to inserted block (for write-back checks)
}

void CacheSet::updateLRU(CacheBlock* block, uint64_t timestamp) {
    if (block) { // Update LRU on access
        block->updateLRU(timestamp);
    }
}

std::vector<CacheBlock>& CacheSet::getBlocks() {
    return blocks; // Getter - allows Cache to check dirty bits on eviction
}
