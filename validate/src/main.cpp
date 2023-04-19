
#include <iostream>
#include <cstdint>

#include "lmath/factorial.h"

int main(int argc, char* argv[]) {
    Factorial f;

    if (argc != 2) {
      std::cerr << "Usage: " << argv[0] << " number" << std::endl;
        return EXIT_FAILURE;
    }
    uint32_t num = (uint32_t) atoi(argv[1]);
    std::cout << " " << num << "! = " << f.fact(num) << std::endl;
    return EXIT_SUCCESS;
}

