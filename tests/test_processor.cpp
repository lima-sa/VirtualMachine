#include <catch2/catch.hpp>
#include "processor.h"
#include "memory.h"

TEST_CASE("Processor reset", "[processor]") {
    Processor p;
    p.reset(0x100);

    REQUIRE(p.psw.ip == 0x100);
    REQUIRE(p.psw.flags == 0);
    REQUIRE_FALSE(p.error);
    REQUIRE_FALSE(p.stop);
}

TEST_CASE("Memory accessible via processor", "[processor]") {
    Processor p;
    Word w; w.d.i = 4242;
    p.getMemory().writeWord(5, w);

    REQUIRE(p.getMemory().readWord(5).d.i == 4242);
}