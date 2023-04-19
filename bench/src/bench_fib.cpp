// src : https://github.com/catchorg/Catch2

#include "lmath/factorial.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>


TEST_CASE("Benchmark Fibonacci", "[!benchmark]") {

    Factorial f;

    BENCHMARK("fibonacci 0") {
        return f.fact(0);
    };

    BENCHMARK("fibonacci 19") {
        return f.fact(19);
    };

}
