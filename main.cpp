#include <iostream>
#include <string>
#include "TraceReader.hpp"
#include "CacheSimulator.hpp"

int main(int argc, char* argv[]) {
    std::string traceFile;

    // Case 1: CLI argument provided
    if (argc >= 2) {
        traceFile = argv[1];
    } 
    else {
        // Case 2: No CLI argument
        std::cout << "Enter trace file name (press Enter for default: test.trace): ";
        std::getline(std::cin, traceFile);

        // Case 3: User pressed Enter
        if (traceFile.empty()) {
            traceFile = "test.trace";
            std::cout << "Using default trace file: test.trace\n";
        }
    }

    // Load trace
    TraceReader reader;
    std::vector<TraceOp> ops = reader.loadTrace(traceFile);

    if (ops.empty()) {
        std::cerr << "Error: Trace file is empty or unreadable: " << traceFile << "\n";
        return 1;
    }

    // Run simulator
    CacheSimulator sim(ops);
    sim.generateAllConfigs();
    sim.runAll();
    std::string resultFile = traceFile;
    size_t dotPos = resultFile.find_last_of('.');
    if (dotPos != std::string::npos) {
        resultFile = resultFile.substr(0, dotPos); // Remove extension
    }
    resultFile += ".result"; // Add .result extension
    sim.writeResults(resultFile);

    std::cout << "Simulation complete. Results written to test.result\n";
    return 0;
}
