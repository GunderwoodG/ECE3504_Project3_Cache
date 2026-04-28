#include "Config.hpp"

Config::Config(int cacheSizeBytes, int blockSizeBytes, int associativity, bool writeBack)
    : cacheSizeBytes(cacheSizeBytes),
      blockSizeBytes(blockSizeBytes),
      associativity(associativity),
      writeBack(writeBack)
{}

Cache Config::buildCache() const {
    return Cache(cacheSizeBytes, blockSizeBytes, associativity, writeBack);
}

std::string Config::mappingTypeString() const {
    if (associativity == 1)
        return "DM";
    if (associativity == 2)
        return "2W";
    if (associativity == 4)
        return "4W";

    // Fully associative: 1 set with N blocks
    return "FA";
}

std::string Config::writePolicyString() const {
    if (writeBack) {
        return "WB";
    } else {
        return "WT";
    }
}
