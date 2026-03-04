#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <stdexcept>
#include <algorithm> 

union Data {
    int32_t i;
    float   f;
};

struct CommandData {
    uint8_t  opcode  : 6;
    uint8_t  bb      : 2;
    uint16_t address1 : 12;
    uint16_t address2 : 12;
};

union Word {
    Data       d;
    CommandData cmd;
};

class Memory {
public:
    Memory(size_t size);
    Memory(const Memory& other);
    Memory(Memory&& other) noexcept;
    Memory& operator=(const Memory& other);
    Memory& operator=(Memory&& other) noexcept;
    ~Memory();

    Word& operator[](size_t index);
    const Word& operator[](size_t index) const;

    size_t size() const;
    void clear();
    void writeWord(size_t address, const Word& word);
    Word readWord(size_t address) const;

private:
    Word* data;
    size_t m_size;
};

#endif // MEMORY_H