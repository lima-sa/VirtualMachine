

#include "processor.h"
#include "command.h"
#include "opcode.h"

#include <sstream>
#include <iomanip>     
#include <chrono>
#include <ctime>

Processor::Processor()
    : memory(65536),        
      error(false),
      stop(false)
{
    log_file.open("vm_execution.log", std::ios::out | std::ios::trunc);
    error_log_file.open("vm_error.log", std::ios::out | std::ios::app);

    if (!log_file.is_open() || !error_log_file.is_open()) {
        std::cerr << "Warning: could not open log files" << std::endl;
    }

    psw.ip = 0;
    psw.flags = 0;
}

Processor::~Processor()
{
    if (log_file.is_open()) log_file.close();
    if (error_log_file.is_open()) error_log_file.close();
}

void Processor::reset(uint16_t initial_ip)
{
    psw.ip = initial_ip;
    psw.flags = 0;
    error = false;
    stop = false;

    logMessage("Processor reset. Initial IP: 0x" + std::to_string(initial_ip));
}

void Processor::run()
{
    logMessage("=== Starting program execution ===");

    while (!stop && !error)
    {
        try
        {
            step();
        }
        catch (const ProcessorException& e)
        {
            logError("ProcessorException: " + std::string(e.what()));
            error = true;
        }
        catch (const std::exception& e)
        {
            logError("Unexpected exception: " + std::string(e.what()));
            error = true;
        }
        catch (...)
        {
            logError("Unknown exception caught");
            error = true;
        }
    }

    if (error)
    {
        logError("Execution terminated with error at IP: 0x" + std::to_string(psw.ip));
    }
    else if (stop)
    {
        logMessage("Program finished normally.");
    }

    logMessage("=== Execution ended ===");
}

void Processor::step()
{
    if (stop || error) return;

    try
    {
        Word instr = memory.readWord(psw.ip);

        std::stringstream ss;
        ss << "Executing at IP: 0x" << std::hex << std::setw(4) << std::setfill('0') << psw.ip << std::dec
           << "  Raw: ";

        uint8_t* bytes = reinterpret_cast<uint8_t*>(&instr);
        for (int i = 0; i < 4; ++i)
        {
            ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(bytes[i]) << " ";
        }
        logMessage(ss.str());

        logMessage("Opcode: 0x"   + std::to_string(instr.cmd.opcode));
        logMessage("BB: 0x"       + std::to_string(instr.cmd.bb));
        logMessage("Addr1: 0x"    + std::to_string(instr.cmd.address1));
        logMessage("Addr2: 0x"    + std::to_string(instr.cmd.address2));

        auto cmd = createCommand(
            instr.cmd.opcode,
            instr.cmd.bb,
            instr.cmd.address1,
            instr.cmd.address2
        );

        if (cmd)
        {
            (*cmd)(*this, memory);
        }
        else
        {
            throw ProcessorException("Invalid or unimplemented opcode: 0x" +
                                     std::to_string(instr.cmd.opcode));
        }

        logMessage("After execution: flags = 0x" + std::to_string(psw.flags));

        psw.ip++;
    }
    catch (const std::exception& e)
    {
        logError("Error in step(): " + std::string(e.what()));
        error = true;
    }
}

std::unique_ptr<Command> Processor::createCommand(
    uint8_t opcode,
    uint8_t bb,
    uint16_t addr1,
    uint16_t addr2)
{
    switch (static_cast<OpCode>(opcode))
    {
        case OpCode::STOP:  return std::make_unique<Halt>       (bb, addr1, addr2);
        case OpCode::IADD:  return std::make_unique<AddInt>     (bb, addr1, addr2);
        case OpCode::ISUB:  return std::make_unique<SubInt>     (bb, addr1, addr2);
        case OpCode::IMUL:  return std::make_unique<MulInt>     (bb, addr1, addr2);
        case OpCode::IDIV:  return std::make_unique<DivInt>     (bb, addr1, addr2);
        case OpCode::ICMP:  return std::make_unique<CompareInt> (bb, addr1, addr2);
        case OpCode::IIN:   return std::make_unique<InputInt>   (bb, addr1, addr2);
        case OpCode::IOUT:  return std::make_unique<OutputInt>  (bb, addr1, addr2);

        case OpCode::RADD:  return std::make_unique<AddFloat>   (bb, addr1, addr2);
        case OpCode::RSUB:  return std::make_unique<SubFloat>   (bb, addr1, addr2);
        case OpCode::RMUL:  return std::make_unique<MulFloat>   (bb, addr1, addr2);
        case OpCode::RDIV:  return std::make_unique<DivFloat>   (bb, addr1, addr2);
        case OpCode::RCMP:  return std::make_unique<CompareFloat>(bb, addr1, addr2);
        case OpCode::RIN:   return std::make_unique<InputFloat> (bb, addr1, addr2);
        case OpCode::ROUT:  return std::make_unique<OutputFloat>(bb, addr1, addr2);

        case OpCode::GO:    return std::make_unique<Jump>       (bb, addr1, addr2);
        case OpCode::JZ:    return std::make_unique<JumpZero>   (bb, addr1, addr2);
        case OpCode::JG:    return std::make_unique<JumpGreater>(bb, addr1, addr2);
        case OpCode::JL:    return std::make_unique<JumpLess>   (bb, addr1, addr2);

        case OpCode::AND:   return std::make_unique<BitwiseAND> (bb, addr1, addr2);
        case OpCode::OR:    return std::make_unique<BitwiseOR>  (bb, addr1, addr2);
        case OpCode::XOR:   return std::make_unique<BitwiseXOR> (bb, addr1, addr2);
        case OpCode::NOT:   return std::make_unique<BitwiseNOT> (bb, addr1, addr2);

        case OpCode::CALL:  return std::make_unique<Call>       (bb, addr1, addr2);
        case OpCode::RET:   return std::make_unique<Return>     (bb, addr1, addr2);

        default:
            throw ProcessorException("Unknown opcode: 0x" + std::to_string(opcode));
    }
}

void Processor::setFlags(uint16_t value)
{
    psw.flags = value;
}

uint16_t Processor::getFlags() const
{
    return psw.flags;
}

void Processor::logMessage(const std::string& message)
{
    if (log_file.is_open())
    {
        log_file << getCurrentTimestamp() << " [INFO]  " << message << std::endl;
    }
}

void Processor::logError(const std::string& message)
{
    if (error_log_file.is_open())
    {
        error_log_file << getCurrentTimestamp() << " [ERROR] " << message << std::endl;
    }
    std::cerr << getCurrentTimestamp() << " ERROR: " << message << std::endl;
}

std::string Processor::getCurrentTimestamp() const
{
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}