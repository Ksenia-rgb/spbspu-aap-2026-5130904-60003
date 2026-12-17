#include "isoscale.hpp"
#include "base-types.hpp"
#include "shape.hpp"
#include <stdexcept>

namespace venediktov {
void isoScale(Shape &fig, const point_t &pos, double factor) {
  if (factor <= 0.0) {
    throw std::invalid_argument("Factor must be positive");
  }
  const point_t old_pos = fig.getFrameRect().pos;
  fig.move(pos);
  const point_t new_pos = fig.getFrameRect().pos;
  const point_t d_pos = {-1 * factor * (new_pos.x - old_pos.x),
                         -1 * factor * (new_pos.y - old_pos.y)};
  fig.move(d_pos.x, d_pos.y);
  fig.scale(factor);
}
} // namespace venediktov
