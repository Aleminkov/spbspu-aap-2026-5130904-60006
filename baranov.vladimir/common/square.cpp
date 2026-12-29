#include "square.hpp"

namespace baranov
{
  Square::Square(const point_t& pos, double side):
    Rectangle(pos, side, side)
  {}
}
