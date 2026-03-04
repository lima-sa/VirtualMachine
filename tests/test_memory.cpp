#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>

#include "memory.h"

TEST_CASE("Memory basic read/write", "[memory]") {
    Memory mem(1024);

    REQUIRE(mem.size() == 1024);

    Word w;
    w.d.i = 123456;
    mem.writeWord(10, w);

    Word read = mem.readWord(10);
    REQUIRE(read.d.i == 123456);

    w.d.f = 3.14159f;
    mem.writeWord(20, w);

    REQUIRE(mem.readWord(20).d.f == Approx(3.14159f));
}

TEST_CASE("Out of bounds throws", "[memory]") {
    Memory mem(100);

    Word dummy;
    REQUIRE_THROWS_AS(mem.writeWord(100, dummy), std::out_of_range);
    REQUIRE_THROWS_AS(mem.readWord(150), std::out_of_range);
}

TEST_CASE("Clear works", "[memory]") {
    Memory mem(64);
    Word w; w.d.i = 999;
    mem.writeWord(0, w);
    REQUIRE(mem.readWord(0).d.i == 999);

    mem.clear();
    REQUIRE(mem.readWord(0).d.i == 0);
}