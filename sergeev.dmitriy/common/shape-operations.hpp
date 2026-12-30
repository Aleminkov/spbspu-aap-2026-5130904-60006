#ifndef SHAPE_OPERATIONS_HPP
#define SHAPE_OPERATIONS_HPP

#include <cstddef>
#include "shape.hpp"

namespace sergeev
{
  void scaleShape(Shape &shape, const point_t &pos, double factor);
  int runDemo(Shape *const *shapes, size_t count);
}

#endif
