# Simple Virtual Machine / Educational Processor

Console-based virtual machine with its own instruction set, supporting integer & float arithmetic, jumps, calls, bitwise operations and I/O.

**Educational project** demonstrating low-level C++ programming, memory management, command pattern, and virtual machine architecture.

## Features

- 16/32-bit word memory model
- Two data types: int32_t, float
- Addressing modes (planned: direct, base+offset via bb field)
- Arithmetic: add/sub/mul/div (int & float)
- Comparisons → flags (zero, sign)
- Control flow: unconditional jump, conditional (JZ, JG, JL)
- Subroutine support: CALL / RET (stack planned)
- Input / Output for int & float
- Detailed execution logging

## Build

```bash
# With tests
mkdir build && cd build
cmake .. -DVM_BUILD_TESTS=ON
cmake --build . --config Release

# Run tests
ctest -V

# Run example program
./vm ../programs/example_sum.txt



```markdown
# Простая виртуальная машина / Обучающий процессор

Учебный проект — интерпретатор собственной системы команд на C++.

Поддерживает целочисленную и вещественную арифметику, переходы, вызовы подпрограмм, побитовые операции, ввод/вывод.

Используется для демонстрации навыков низкоуровневого программирования, паттерна Command, управления памятью.