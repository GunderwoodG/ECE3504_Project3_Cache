#include "TraceReader.hpp"
#include <fstream> // For file I/O
#include <sstream> // For stringstream (parsing lines)
#include <iostream> // For error messages

std::vector<TraceOp> TraceReader::loadTrace(const std::string& filename) const {
    std::vector<TraceOp> ops;
    std::ifstream file(filename);

    if (!file.is_open()) { // Safety check
        std::cerr << "Error: Could not open trace file: " << filename << "\n";
        return ops;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        TraceOp op = parseLine(line);
        ops.push_back(op);
    }

    return ops;
}

TraceOp TraceReader::parseLine(const std::string& line) const {
    std::stringstream ss(line);
    std::string type, addrStr;

    ss >> type >> addrStr; // Parse line into type and address string
    TraceOp op;

    op.isWrite = (type == "write"); // Determine read/write

    // Convert hex string to uint32_t
    uint32_t address = 0;
    if (addrStr.rfind("0x", 0) == 0 || addrStr.rfind("0X", 0) == 0) { // Uses regex to check for "0x" prefix; also handles capitalization
        address = std::stoul(addrStr, nullptr, 16); // Convert hex string to uint32_t
    } else {
        address = std::stoul(addrStr); // fallback to decimal
    }

    op.address = address;
    return op;
}
