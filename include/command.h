#ifndef COMMAND_H
#define COMMAND_H

#include <cstdint>
#include "memory.h"
#include "opcode.h"

class Processor;

class Command {
public:
    virtual ~Command() = default;
    virtual void operator()(Processor& processor, Memory& memory) = 0;

    static uint16_t calculateAddress(uint8_t bb, uint16_t address, int32_t reg_value) {
        return address + ((bb & 0x01) ? reg_value : 0);
    }

protected:
    CommandData cmd;

    Command(uint8_t opcode, uint8_t bb, uint16_t addr1, uint16_t addr2) {
        cmd.opcode   = opcode;
        cmd.bb       = bb;
        cmd.address1 = addr1;
        cmd.address2 = addr2;
    }
};

// Объявления всех конкретных команд
class Halt;
class AddInt;
class SubInt;
class MulInt;
class DivInt;
class CompareInt;
class InputInt;
class OutputInt;
class AddFloat;
class SubFloat;
class MulFloat;
class DivFloat;
class CompareFloat;
class InputFloat;
class OutputFloat;
class Jump;
class JumpZero;
class JumpGreater;
class JumpLess;
class BitwiseAND;
class BitwiseOR;
class BitwiseXOR;
class BitwiseNOT;
class Call;
class Return;

#endif // COMMAND_H