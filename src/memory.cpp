
#include "memory.h"

#include <cstring>      
#include <algorithm>    
#include <stdexcept>    

Memory::Memory(size_t size)
    : m_size(size)
{
    if (size == 0) {
        throw std::invalid_argument("Memory size cannot be zero");
    }

    data = new Word[size]();  
}

Memory::Memory(const Memory& other)
    : m_size(other.m_size)
{
    data = new Word[m_size];
    std::copy(other.data, other.data + m_size, data);
}

Memory::Memory(Memory&& other) noexcept
    : data(other.data),
      m_size(other.m_size)
{
    other.data = nullptr;
    other.m_size = 0;
}

Memory& Memory::operator=(const Memory& other)
{
    if (this != &other)
    {
        delete[] data;

        m_size = other.m_size;
        data = new Word[m_size];
        std::copy(other.data, other.data + m_size, data);
    }
    return *this;
}

Memory& Memory::operator=(Memory&& other) noexcept
{
    if (this != &other)
    {
        delete[] data;

        data = other.data;
        m_size = other.m_size;

        other.data = nullptr;
        other.m_size = 0;
    }
    return *this;
}

Memory::~Memory()
{
    delete[] data;
}

Word& Memory::operator[](size_t index)
{
    if (index >= m_size)
    {
        throw std::out_of_range("Memory access out of bounds: index " +
                                std::to_string(index) +
                                " >= size " + std::to_string(m_size));
    }
    return data[index];
}

const Word& Memory::operator[](size_t index) const
{
    if (index >= m_size)
    {
        throw std::out_of_range("Memory access out of bounds (const): index " +
                                std::to_string(index) +
                                " >= size " + std::to_string(m_size));
    }
    return data[index];
}

size_t Memory::size() const
{
    return m_size;
}

void Memory::clear()
{
    std::fill(data, data + m_size, Word{});  
}

void Memory::writeWord(size_t address, const Word& word)
{
    if (address >= m_size)
    {
        throw std::out_of_range("Memory write out of bounds: address " +
                                std::to_string(address) +
                                " >= size " + std::to_string(m_size));
    }
    data[address] = word;
}

Word Memory::readWord(size_t address) const
{
    if (address >= m_size)
    {
        throw std::out_of_range("Memory read out of bounds: address " +
                                std::to_string(address) +
                                " >= size " + std::to_string(m_size));
    }
    return data[address];
}