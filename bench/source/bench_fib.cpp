// src : https://github.com/catchorg/Catch2

#include "lmath/factorial.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>

#include <cstdint>

TEST_CASE("Benchmark Fibonacci", "[!benchmark]") {

    Factorial f;

    BENCHMARK("fibonacci 10") {
        return f.fact(10);
    };

    BENCHMARK("fibonacci 25") {
        return f.fact(25);
    };

}
