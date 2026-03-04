
#include "command.h"
#include "processor.h"
#include "opcode.h"

#include <iostream>
#include <limits>      
#include <cmath>       

Halt::Halt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::STOP), bb, addr1, addr2)
{}

void Halt::operator()(Processor& processor, Memory&)
{
    processor.stop = true;
    processor.logMessage("Halt: Stopping the processor");
}
AddInt::AddInt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::IADD), bb, addr1, addr2)
{}

void AddInt::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    int32_t old = w1.d.i;
    w1.d.i += w2.d.i;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.i == 0) flags |= 0x0001;           // ZF
    if (w1.d.i < 0)  flags |= 0x0002;           // SF
    processor.setFlags(flags);

    processor.logMessage("IADD  " + std::to_string(old) + " + " + std::to_string(w2.d.i) +
                         " = " + std::to_string(w1.d.i) + "  (flags: " + std::to_string(flags) + ")");
}
SubInt::SubInt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::ISUB), bb, addr1, addr2)
{}

void SubInt::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    int32_t old = w1.d.i;
    w1.d.i -= w2.d.i;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.i == 0) flags |= 0x0001;
    if (w1.d.i < 0)  flags |= 0x0002;

    processor.setFlags(flags);

    processor.logMessage("ISUB  " + std::to_string(old) + " - " + std::to_string(w2.d.i) +
                         " = " + std::to_string(w1.d.i));
}
MulInt::MulInt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::IMUL), bb, addr1, addr2)
{}

void MulInt::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    int32_t old = w1.d.i;
    w1.d.i *= w2.d.i;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.i == 0) flags |= 0x0001;
    if (w1.d.i < 0)  flags |= 0x0002;

    processor.setFlags(flags);

    processor.logMessage("IMUL  " + std::to_string(old) + " * " + std::to_string(w2.d.i) +
                         " = " + std::to_string(w1.d.i));
}
DivInt::DivInt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::IDIV), bb, addr1, addr2)
{}

void DivInt::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    if (w2.d.i == 0)
    {
        processor.error = true;
        processor.logMessage("IDIV: Division by zero");
        return;
    }

    int32_t old = w1.d.i;
    w1.d.i /= w2.d.i;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.i == 0) flags |= 0x0001;
    if (w1.d.i < 0)  flags |= 0x0002;

    processor.setFlags(flags);

    processor.logMessage("IDIV  " + std::to_string(old) + " / " + std::to_string(w2.d.i) +
                         " = " + std::to_string(w1.d.i));
}
CompareInt::CompareInt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::ICMP), bb, addr1, addr2)
{}

void CompareInt::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    int32_t diff = w1.d.i - w2.d.i;

    uint16_t flags = 0;
    if (diff == 0) flags |= 0x0001;     // ZF
    if (diff <  0) flags |= 0x0002;     // SF

    processor.setFlags(flags);

    processor.logMessage("ICMP  " + std::to_string(w1.d.i) + " vs " + std::to_string(w2.d.i) +
                         " → ZF=" + ((flags & 0x0001) ? "1" : "0") +
                         " SF=" + ((flags & 0x0002) ? "1" : "0"));
}
InputInt::InputInt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::IIN), bb, addr1, addr2)
{}

void InputInt::operator()(Processor& processor, Memory& memory)
{
    uint16_t addr = calculateAddress(cmd.bb, cmd.address1, 0);

    int32_t value;
    std::cout << "[IIN] Enter integer: ";
    if (!(std::cin >> value))
    {
        processor.error = true;
        processor.logMessage("IIN: Input error");
        std::cin.clear();
        return;
    }

    Word w;
    w.d.i = value;
    memory.writeWord(addr, w);

    processor.logMessage("IIN: " + std::to_string(value) + " → addr 0x" + std::to_string(addr));
}

OutputInt::OutputInt(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::IOUT), bb, addr1, addr2)
{}

void OutputInt::operator()(Processor& processor, Memory& memory)
{
    uint16_t addr = calculateAddress(cmd.bb, cmd.address1, 0);
    Word w = memory.readWord(addr);

    std::cout << w.d.i << "\n";

    processor.logMessage("IOUT: " + std::to_string(w.d.i) + " from 0x" + std::to_string(addr));
}
AddFloat::AddFloat(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::RADD), bb, addr1, addr2)
{}

void AddFloat::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    float old = w1.d.f;
    w1.d.f += w2.d.f;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.f == 0.0f) flags |= 0x0001;
    if (w1.d.f <  0.0f) flags |= 0x0002;
    if (std::isinf(w1.d.f) || std::isnan(w1.d.f)) processor.error = true;

    processor.setFlags(flags);

    processor.logMessage("RADD  " + std::to_string(old) + " + " + std::to_string(w2.d.f) +
                         " = " + std::to_string(w1.d.f));
}
SubFloat::SubFloat(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::RSUB), bb, addr1, addr2)
{}

void SubFloat::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    float old = w1.d.f;
    w1.d.f -= w2.d.f;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.f == 0.0f) flags |= 0x0001;
    if (w1.d.f <  0.0f) flags |= 0x0002;

    processor.setFlags(flags);

    processor.logMessage("RSUB  " + std::to_string(old) + " - " + std::to_string(w2.d.f) +
                         " = " + std::to_string(w1.d.f));
}

MulFloat::MulFloat(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::RMUL), bb, addr1, addr2)
{}

void MulFloat::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    float old = w1.d.f;
    w1.d.f *= w2.d.f;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.f == 0.0f) flags |= 0x0001;
    if (w1.d.f <  0.0f) flags |= 0x0002;

    processor.setFlags(flags);

    processor.logMessage("RMUL  " + std::to_string(old) + " * " + std::to_string(w2.d.f) +
                         " = " + std::to_string(w1.d.f));
}

DivFloat::DivFloat(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::RDIV), bb, addr1, addr2)
{}

void DivFloat::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    if (w2.d.f == 0.0f || std::isinf(w2.d.f))
    {
        processor.error = true;
        processor.logMessage("RDIV: Division by zero or infinity");
        return;
    }

    float old = w1.d.f;
    w1.d.f /= w2.d.f;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.f == 0.0f) flags |= 0x0001;
    if (w1.d.f <  0.0f) flags |= 0x0002;

    processor.setFlags(flags);

    processor.logMessage("RDIV  " + std::to_string(old) + " / " + std::to_string(w2.d.f) +
                         " = " + std::to_string(w1.d.f));
}

CompareFloat::CompareFloat(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::RCMP), bb, addr1, addr2)
{}

void CompareFloat::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    float diff = w1.d.f - w2.d.f;

    uint16_t flags = 0;
    if (diff == 0.0f) flags |= 0x0001;
    if (diff <  0.0f) flags |= 0x0002;

    processor.setFlags(flags);

    processor.logMessage("RCMP  " + std::to_string(w1.d.f) + " vs " + std::to_string(w2.d.f) +
                         " → ZF=" + ((flags & 0x0001) ? "1" : "0") +
                         " SF=" + ((flags & 0x0002) ? "1" : "0"));
}

InputFloat::InputFloat(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::RIN), bb, addr1, addr2)
{}

void InputFloat::operator()(Processor& processor, Memory& memory)
{
    uint16_t addr = calculateAddress(cmd.bb, cmd.address1, 0);

    float value;
    std::cout << "[RIN] Enter float: ";
    if (!(std::cin >> value))
    {
        processor.error = true;
        processor.logMessage("RIN: Input error");
        std::cin.clear();
        return;
    }

    Word w;
    w.d.f = value;
    memory.writeWord(addr, w);

    processor.logMessage("RIN: " + std::to_string(value) + " → addr 0x" + std::to_string(addr));
}

OutputFloat::OutputFloat(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::ROUT), bb, addr1, addr2)
{}

void OutputFloat::operator()(Processor& processor, Memory& memory)
{
    uint16_t addr = calculateAddress(cmd.bb, cmd.address1, 0);
    Word w = memory.readWord(addr);

    std::cout << w.d.f << "\n";

    processor.logMessage("ROUT: " + std::to_string(w.d.f) + " from 0x" + std::to_string(addr));
}

Jump::Jump(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::GO), bb, addr1, addr2)
{}

void Jump::operator()(Processor& processor, Memory&)
{
    uint16_t target = calculateAddress(cmd.bb, cmd.address1, 0);
    processor.psw.ip = target;  // здесь без -1, т.к. step() делает +1 после выполнения
    processor.logMessage("GO to 0x" + std::to_string(target));
}

JumpZero::JumpZero(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::JZ), bb, addr1, addr2)
{}

void JumpZero::operator()(Processor& processor, Memory&)
{
    if (processor.getFlags() & 0x0001)  // ZF
    {
        uint16_t target = calculateAddress(cmd.bb, cmd.address1, 0);
        processor.psw.ip = target;
        processor.logMessage("JZ taken to 0x" + std::to_string(target));
    }
    else
    {
        processor.logMessage("JZ not taken");
    }
}

JumpGreater::JumpGreater(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::JG), bb, addr1, addr2)
{}

void JumpGreater::operator()(Processor& processor, Memory&)
{
    uint16_t flags = processor.getFlags();
    if ((flags & 0x0001) == 0 && (flags & 0x0002) == 0)  // !ZF && !SF
    {
        uint16_t target = calculateAddress(cmd.bb, cmd.address1, 0);
        processor.psw.ip = target;
        processor.logMessage("JG taken to 0x" + std::to_string(target));
    }
    else
    {
        processor.logMessage("JG not taken");
    }
}

JumpLess::JumpLess(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::JL), bb, addr1, addr2)
{}

void JumpLess::operator()(Processor& processor, Memory&)
{
    if (processor.getFlags() & 0x0002)  // SF
    {
        uint16_t target = calculateAddress(cmd.bb, cmd.address1, 0);
        processor.psw.ip = target;
        processor.logMessage("JL taken to 0x" + std::to_string(target));
    }
    else
    {
        processor.logMessage("JL not taken");
    }
}

BitwiseAND::BitwiseAND(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::AND), bb, addr1, addr2)
{}

void BitwiseAND::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    w1.d.i &= w2.d.i;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.i == 0) flags |= 0x0001;

    processor.setFlags(flags);
    processor.logMessage("AND   result = " + std::to_string(w1.d.i));
}

BitwiseOR::BitwiseOR(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::OR), bb, addr1, addr2)
{}

void BitwiseOR::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    w1.d.i |= w2.d.i;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.i == 0) flags |= 0x0001;

    processor.setFlags(flags);
    processor.logMessage("OR    result = " + std::to_string(w1.d.i));
}

BitwiseXOR::BitwiseXOR(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::XOR), bb, addr1, addr2)
{}

void BitwiseXOR::operator()(Processor& processor, Memory& memory)
{
    uint16_t eff_addr1 = calculateAddress(cmd.bb, cmd.address1, 0);
    uint16_t eff_addr2 = calculateAddress(cmd.bb, cmd.address2, 0);

    Word w1 = memory.readWord(eff_addr1);
    Word w2 = memory.readWord(eff_addr2);

    w1.d.i ^= w2.d.i;

    memory.writeWord(eff_addr1, w1);

    uint16_t flags = 0;
    if (w1.d.i == 0) flags |= 0x0001;

    processor.setFlags(flags);
    processor.logMessage("XOR   result = " + std::to_string(w1.d.i));
}

BitwiseNOT::BitwiseNOT(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::NOT), bb, addr1, addr2)
{}

void BitwiseNOT::operator()(Processor& processor, Memory& memory)
{
    uint16_t addr = calculateAddress(cmd.bb, cmd.address1, 0);
    Word w = memory.readWord(addr);

    w.d.i = ~w.d.i;

    memory.writeWord(addr, w);

    uint16_t flags = 0;
    if (w.d.i == 0) flags |= 0x0001;

    processor.setFlags(flags);
    processor.logMessage("NOT   result = " + std::to_string(w.d.i));
}

Call::Call(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::CALL), bb, addr1, addr2)
{}

void Call::operator()(Processor& processor, Memory&)
{
    uint16_t target = calculateAddress(cmd.bb, cmd.address1, 0);
    processor.psw.ip = target;
    processor.logMessage("CALL to 0x" + std::to_string(target) + "  (no stack push yet)");
}

Return::Return(uint8_t bb, uint16_t addr1, uint16_t addr2)
    : Command(static_cast<uint8_t>(OpCode::RET), bb, addr1, addr2)
{}

void Return::operator()(Processor& processor, Memory&)
{
    processor.logMessage("RET  (no stack pop yet - behavior undefined)");
}