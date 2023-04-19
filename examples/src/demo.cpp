
#include <iostream>
#include <cstdint>
#include <stdlib.h>  

#include "lmath/factorial.h"

int main(int argc, char* argv[]) {
    Factorial f;
    uint32_t num = 10;

    if (argc == 2) {
      num = (uint32_t) atoi(argv[1]);
    }

    std::cout << " " << num << "! = " << f.fact(num) << std::endl;
    return EXIT_SUCCESS;
}

