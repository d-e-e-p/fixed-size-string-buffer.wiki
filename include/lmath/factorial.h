
#include <cstdint>


/// @class Factorial
/// @brief Recursive factorial
class Factorial {
  public:
  uint32_t fact( uint32_t n ) {
    return n <= 1 ? n : fact(n-1) * n;
  }
};

