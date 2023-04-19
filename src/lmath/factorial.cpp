
#include <cstdint>
#include "lmath/factorial.h"


uint32_t Factorial::fact( uint32_t n ) {
  return n <= 1 ? 1 : fact(n-1) * n;
}
