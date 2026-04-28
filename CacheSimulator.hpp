// CacheSimulator.hpp - 4/28/2026 - gunderwood
// Runs simulations and holds results for output

#ifndef CACHESIMULATOR_HPP
#define CACHESIMULATOR_HPP

#include <vector>
#include <string>
#include "Config.hpp"
#include "TraceReader.hpp"

// Holds stats for ONE configuration
struct SimulationResult {
    int cacheSizeBytes;
    int blockSizeBytes;
    std::string mappingType;
    std::string writePolicy;
    double hitRate;
    uint64_t bytesFromMemory;
    uint64_t bytesToMemory;
    int blocksPerSet;
};

class CacheSimulator {
public:
    explicit CacheSimulator(const std::vector<TraceOp>& traceOps); // Constructor takes parsed trace

    void generateAllConfigs(); // Generate 128 configs

    void runAll(); // Run all simulations

    void writeResults(const std::string& filename) const; // Write results to output file; writes on finish

private:
    std::vector<TraceOp> trace;
    std::vector<Config> configs;
    std::vector<SimulationResult> results;

    void recordResult(const Config& cfg, const Cache& cache); // Helper to add one result
};

#endif // CACHESIMULATOR_HPP
