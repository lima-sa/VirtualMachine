#ifndef OPCODE_H
#define OPCODE_H

#include <cstdint>

enum class OpCode : uint8_t {
    STOP  = 0x00,
    IADD  = 0x01,
    ISUB  = 0x02,
    IMUL  = 0x03,
    IDIV  = 0x04,
    IMOD  = 0x05,
    ICMP  = 0x06,
    IIN   = 0x08,
    IOUT  = 0x09,
    RADD  = 0x0B,
    RSUB  = 0x0C,
    RMUL  = 0x0D,
    RDIV  = 0x0E,
    RCMP  = 0x10,
    RIN   = 0x12,
    ROUT  = 0x13,
    GO    = 0x3C,
    JZ    = 0x3D,
    JG    = 0x3E,
    JL    = 0x3F,
    AND   = 0x40,
    OR    = 0x41,
    XOR   = 0x42,
    NOT   = 0x43,
    CALL  = 0x44,
    RET   = 0x45
};

#endif // OPCODE_H