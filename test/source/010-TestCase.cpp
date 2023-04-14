// from https://github.com/catchorg/Catch2
// 010-TestCase.cpp
// And write tests in the same file:

#include "lmath/factorial.h"

#include <catch2/catch_test_macros.hpp>

Factorial f;

TEST_CASE( "Factorial of 0 is 1 ", "[single-file]" ) {
    REQUIRE( f.fact(0) == 1 );
}

TEST_CASE( "Factorials of 1 and higher are computed", "[single-file]" ) {
    REQUIRE( f.fact(1) == 1 );
    REQUIRE( f.fact(2) == 2 );
    REQUIRE( f.fact(3) == 6 );
    REQUIRE( f.fact(10) == 3628800 );
}

