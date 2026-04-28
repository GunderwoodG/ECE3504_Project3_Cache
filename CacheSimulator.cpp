#include "CacheSimulator.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>

CacheSimulator::CacheSimulator(const std::vector<TraceOp>& traceOps) : trace(traceOps) {}

void CacheSimulator::generateAllConfigs() {
    configs.clear();

    // Instructions 1KiB, 4KiB, 8KiB, 64KiB ==>
    // Cache sizes (bytes)
    int cacheSizes[] = {1024, 4096, 8192, 65536};

    // Instructions: 2words (8 Bytes), 8 words (32 Bytes), 16 words (64 Bytes), 32 words (128 Bytes)
    // Block sizes (bytes)
    int blockSizes[] = {8, 32, 64, 128};

    // Associativities
    int associativities[] = {1, 2, 4, -1}; // -1 = FA

    // Write policies
    bool writePolicies[] = { true, false }; // true = WB, false = WT
    for (int c : cacheSizes) {
        for (int b : blockSizes) {
            for (int a : associativities) {
                for (bool wb : writePolicies) {
                    int assoc = a;
                    if (assoc == -1) {
                        assoc = c / b; // FA means all blocks in one set
                    }
                    configs.emplace_back(c, b, assoc, wb);
                }
            }
        }
    }
}

void CacheSimulator::runAll() {
    results.clear();

    for (const Config& cfg : configs) {
        Cache cache = cfg.buildCache();

        // Run trace
        for (const TraceOp& op : trace) {
            cache.access(op.address, op.isWrite);
        }

        // Record results
        recordResult(cfg, cache);
    }
}

void CacheSimulator::recordResult(const Config& cfg, const Cache& cache) {
    SimulationResult res;

    res.cacheSizeBytes = cfg.cacheSizeBytes;
    res.blockSizeBytes = cfg.blockSizeBytes;
    res.mappingType = cfg.mappingTypeString();
    res.writePolicy = cfg.writePolicyString();

    uint64_t hits = cache.getHits();
    uint64_t misses = cache.getMisses();
    uint64_t total = hits + misses;

    if (total == 0) {
        res.hitRate = 0.0; // If no accesses hit rate = 0
    } else {
        res.hitRate = static_cast<double>(hits) / total; // Cast for divsion
    }

    res.bytesFromMemory = cache.getBytesFromMemory();
    res.bytesToMemory = cache.getBytesToMemory();
    res.blocksPerSet = cache.getBlocksPerSet();

    results.push_back(res);
}

void CacheSimulator::writeResults(const std::string& filename) const {
    std::ofstream out(filename);

    if (!out.is_open()) { // Safety check
        std::cerr << "Error: Could not write to output file: " << filename << std::endl;
        return;
    }

    for (const SimulationResult& r : results) {
        out << r.cacheSizeBytes << "\t" << r.blockSizeBytes << "\t" << r.mappingType << "\t"
            << r.writePolicy << "\t" << std::fixed << std::setprecision(2) << r.hitRate << "\t"
            << r.bytesFromMemory << "\t" << r.bytesToMemory << "\t" << r.blocksPerSet << "\n";
    }
}
