
#include "lmath/factorial.h"

int Factorial::fact(int n) {
  return n <= 1 ? 1 : n * fact(n-1);
}
