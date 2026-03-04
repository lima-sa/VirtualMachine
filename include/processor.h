#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "memory.h"
#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <memory>

class Processor {
public:
    struct PSW {
        uint16_t ip;
        uint16_t flags;
    };

    Processor();
    void reset(uint16_t initial_ip);
    void run();
    void step();

    Memory& getMemory() { return memory; }

    Memory memory;
    PSW psw;
    bool error;
    bool stop;

    void setFlags(uint16_t value);
    uint16_t getFlags() const;
    void logMessage(const std::string& message);
    void logError(const std::string& message);

    class ProcessorException : public std::runtime_error {
    public:
        ProcessorException(const std::string& message) : std::runtime_error(message) {}
    };

    std::unique_ptr<Command> createCommand(uint8_t opcode, uint8_t bb, uint16_t addr1, uint16_t addr2);

private:
    void executeCommand();
    std::ofstream log_file;
    std::ofstream error_log_file;
    std::string getCurrentTimestamp() const;
};

#endif // PROCESSOR_H