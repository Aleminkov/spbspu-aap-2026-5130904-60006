#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace aleshin
{
  double getTotalArea(const Shape * const * shapes, std::size_t n);
  rectangle_t getTotalFrameRect(const Shape * const * shapes, std::size_t n);
  void scaleAbout(Shape & shape, point_t p, double k);
  void scaleAll(Shape * const * shapes, std::size_t n, point_t p, double k);
}

#endif
