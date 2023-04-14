
#include <cstdint>


/// @class Factorial
/// @brief Recursive factorial
class Factorial {
  public:
  /// @brief return n!
  /// @param[in] n small int
  /// @return n! as long as n is not too large, otherwise, 0
  uint32_t fact( uint32_t n ) {
    return n <= 1 ? 1 : fact(n-1) * n;
  }
};

