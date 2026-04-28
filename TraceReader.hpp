// TraceReader.hpp - 4/28/2026 - gunderwood
// TraceReader class reads input file and return list of operations

#ifndef TRACEREADER_HPP
#define TRACEREADER_HPP

#include <vector>
#include <string>
#include <cstdint>

struct TraceOp {
    bool isWrite;      // true = write, false = read
    uint32_t address;  // 32-bit memory address
};

class TraceReader {
public:
    std::vector<TraceOp> loadTrace(const std::string& filename) const; // Load trace file and return list of operations

private:
    TraceOp parseLine(const std::string& line) const; // Helper parses lines "read addressHex" or "write addressHex"
};

#endif // TRACEREADER_HPP
