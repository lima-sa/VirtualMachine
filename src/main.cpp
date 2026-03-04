// src/main.cpp

#include "memory.h"
#include "processor.h"
#include "opcode.h"  // для OpCode, если нужно в будущем

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>  
#include <ctime>    

// Функция для записи ошибки в лог 
void logError(const std::string& message) {
    std::ofstream errorLog("error.log", std::ios::app);
    if (errorLog.is_open()) {
        std::time_t now = std::time(nullptr);
        errorLog << std::ctime(&now) << message << std::endl;
    }
}

// Основная функция загрузки программы из файла
bool loadProgram(const std::string& filename, Memory& memory, uint16_t& initial_ip) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open file: " + filename);
    }

    std::string line;
    size_t address = 0;
    size_t line_number = 0;
    initial_ip = 0;  // по умолчанию

    while (std::getline(file, line)) {
        line_number++;
        if (line.empty() || line[0] == '#') {
            continue;  // пропуск пустых строк и комментариев
        }

        std::istringstream iss(line);
        char type;
        iss >> type;

        switch (type) {
            case 'a': {  // установка адреса
                if (!(iss >> std::hex >> address)) {
                    throw std::runtime_error("Invalid address format at line " + std::to_string(line_number));
                }
                std::cout << "Setting address to: 0x" << std::hex << address << std::dec << std::endl;
                break;
            }

            case 'e': {  // установка начального IP
                if (!(iss >> std::hex >> initial_ip)) {
                    throw std::runtime_error("Invalid initial IP format at line " + std::to_string(line_number));
                }
                std::cout << "Entry point set to: 0x" << std::hex << initial_ip << std::dec << std::endl;
                break;
            }

            case 'i': {  // целое число (int32_t)
                int32_t value;
                if (!(iss >> value)) {
                    throw std::runtime_error("Invalid integer format at line " + std::to_string(line_number));
                }
                Word word;
                word.d.i = value;
                memory.writeWord(address, word);
                address += 1;  
                break;
            }

            case 'r': {  // вещественное число (float)
                float value;
                if (!(iss >> value)) {
                    throw std::runtime_error("Invalid float format at line " + std::to_string(line_number));
                }
                Word word;
                word.d.f = value;
                memory.writeWord(address, word);
                address += 1;
                break;
            }

            case 'k': {  // команда (opcode bb addr1 addr2)
                int opcode_int, bb_int;
                uint16_t addr1, addr2;
                if (!(iss >> std::hex >> opcode_int >> bb_int >> addr1 >> addr2)) {
                    throw std::runtime_error("Invalid command format at line " + std::to_string(line_number));
                }
                Word word;
                word.cmd.opcode   = static_cast<uint8_t>(opcode_int);
                word.cmd.bb       = static_cast<uint8_t>(bb_int);
                word.cmd.address1 = addr1;
                word.cmd.address2 = addr2;
                memory.writeWord(address, word);
                address += 1;
                break;
            }

            case 's': {  // конец программы
                std::cout << "Program loaded successfully." << std::endl;
                return true;
            }

            default:
                throw std::runtime_error("Unknown line type '" + std::string(1, type) +
                                         "' at line " + std::to_string(line_number));
        }
    }

    std::cerr << "Unexpected end of file (no 's' marker found)" << std::endl;
    return false;
}

int main() {
    std::string filename;

    std::cout << "Virtual Machine Emulator" << std::endl;
    std::cout << "Enter input file name (or drag & drop): ";
    std::getline(std::cin, filename);

    if (filename.empty()) {
        std::cerr << "No filename provided." << std::endl;
        return 1;
    }

    Processor processor;

    try {
        uint16_t initial_ip = 0;

        if (!loadProgram(filename, processor.getMemory(), initial_ip)) {
            std::string msg = "Failed to load program from file: " + filename;
            std::cerr << msg << std::endl;
            logError(msg);
            return 1;
        }

        std::cout << "\nStarting execution at IP = 0x" << std::hex << initial_ip << std::dec << std::endl;

        processor.reset(initial_ip);
        processor.run();

        if (processor.error) {
            std::cout << "Execution stopped due to error." << std::endl;
        } else if (processor.stop) {
            std::cout << "Program completed normally." << std::endl;
        }
    }
    catch (const Processor::ProcessorException& e) {
        std::string msg = "Processor error: " + std::string(e.what());
        std::cerr << msg << std::endl;
        logError(msg);
        return 1;
    }
    catch (const std::exception& e) {
        std::string msg = "Unexpected error: " + std::string(e.what());
        std::cerr << msg << std::endl;
        logError(msg);
        return 1;
    }

    return 0;
}