#include "CacheBlock.hpp"

CacheBlock::CacheBlock() : valid(false), dirty(false), tag(0), lastUsed(0) {} // Init block

void CacheBlock::updateLRU(uint64_t timestamp) { // Setter - update last used time
    lastUsed = timestamp; 
}

void CacheBlock::setDirty(bool value) { // Setter - mark block dirty (write-back only)
    dirty = value;
}
