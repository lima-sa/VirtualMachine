cmake_minimum_required(VERSION 3.15)
project(VirtualMachine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Основная программа
add_executable(vm
    src/main.cpp
    src/memory.cpp
    src/processor.cpp
    src/command.cpp
)

target_include_directories(vm PRIVATE include src)

# ───────────────────────────────────────────────
# Unit-тесты (Catch2)
# ───────────────────────────────────────────────
option(VM_BUILD_TESTS "Build unit tests with Catch2" ON)

if(VM_BUILD_TESTS)
    enable_testing()

    add_executable(vm_tests
        tests/test_memory.cpp
        tests/test_processor.cpp
        src/memory.cpp
        src/processor.cpp
        src/command.cpp
    )

    target_include_directories(vm_tests PRIVATE
        include
        src
        tests
    )

    
    add_test(NAME MemoryTests     COMMAND vm_tests "[memory]")
    add_test(NAME ProcessorTests  COMMAND vm_tests "[processor]")
endif()