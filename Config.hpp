// Config.hpp - 4/28/2026 - gunderwood
/*
Configuration class for cache simulator, holds all config parameters and builds Cache object
Associativity is passed as 1, 2, 4, or 0 for fully associative (computed externally)
Formatting from Requirements:
    1. Cache size (in bytes)
    2. Block size (in bytes)
    3. Mapping type (DM, 2W, 4W, and FA for direct-mapped, 2-way and 4-way
    set associative, and fully-associative caches respectively)
    4. Write policy (WB, WT)
    5. Hit rate (two decimal points)
    6. Total bytes transferred from memory to the cache
    7. Total bytes transferred from cache to memory
    8. Number of blocks within each block set.
*/

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include "Cache.hpp"

class Config {
public:
    int cacheSizeBytes;
    int blockSizeBytes;
    int associativity;   // 1, 2, 4, or fully associative (computed externally)
    bool writeBack;      // true = WB, false = WT

    Config(int cacheSizeBytes, int blockSizeBytes, int associativity, bool writeBack);

    Cache buildCache() const; // Build Cache object

    std::string mappingTypeString() const; // Mapping type string: DM, 2W, 4W, FA

    std::string writePolicyString() const;// Write policy string: WB or WT
};

#endif // CONFIG_HPP
