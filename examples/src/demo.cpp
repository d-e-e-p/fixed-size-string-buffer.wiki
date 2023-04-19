
#include <iostream>
#include <cstdlib>
#include <limits>

#include "lmath/factorial.h"


// after 19! values are not sane
int main() {
    Factorial f;

    auto max = std::numeric_limits<int>::max();
    std::cout << "max int is: " << max << std::endl;

    constexpr int num = 15;
    for (auto i=0; i < num; ++i) {
      std::cout << " " << i << "! = " << f.fact(i) << std::endl;
    }
    return EXIT_SUCCESS;
}

