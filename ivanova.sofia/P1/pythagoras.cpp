#include "pythagoras.hpp"

bool ivanova::isPythagoreanTriple(int x, int y, int z)
{
  const bool cond1 = (x * x + y * y == z * z);
  const bool cond2 = (x * x + z * z == y * y);
  const bool cond3 = (y * y + z * z == x * x);

  return cond1 || cond2 || cond3;
}
