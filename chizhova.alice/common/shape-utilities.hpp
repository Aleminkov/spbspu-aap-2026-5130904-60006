#ifndef SHAPE_UTILITIES_HPP
#define SHAPE_UTILITIES_HPP

#include <cstddef>
#include <iosfwd>
#include "rectangle.hpp"
#include "regular.hpp"
#include "ring.hpp"

namespace chizhova
{
  constexpr int success = 0;
  constexpr int invalid_input = 1;
  constexpr int execution_error = 2;

  struct DemoShapes
  {
    DemoShapes();
    Rectangle rectangle;
    Regular regular;
    Ring ring;
  };

  double getTotalArea(const Shape* const shapes[], std::size_t count);
  rectangle_t getGroupFrame(const Shape* const shapes[], std::size_t count);
  void scaleShapes(Shape* const shapes[], std::size_t count, const point_t& pivot, double factor);
  void printSummary(
      std::ostream& out, const char* title, const Shape* const shapes[], const char* const names[], std::size_t count);
  void runScalingDemo(
      std::istream& input, std::ostream& output, Shape* const shapes[], const char* const names[], std::size_t count);
}

#endif
