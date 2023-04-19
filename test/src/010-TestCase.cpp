// from https://github.com/catchorg/Catch2/blob/devel/examples/010-TestCase.cpp
// 010-TestCase.cpp

#include <catch2/catch_test_macros.hpp>
#include "lmath/factorial.h"

Factorial f;

TEST_CASE( "Factorial of 0 is 1 ", "[factorial]" ) {
    REQUIRE( f.fact(0) == 1 );
}

TEST_CASE( "Factorials of 1 and higher are computed", "[factorial]" ) {
    REQUIRE( f.fact(1) == 1 );
    REQUIRE( f.fact(2) == 2 );
    REQUIRE( f.fact(3) == 6 );
    REQUIRE( f.fact(10) == 3628800 );
}

