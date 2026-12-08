#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/composite-shape.hpp"
#include "../common/shape-utilities.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/ring.hpp"
#include "../common/shapes/xquare.hpp"

namespace
{
  constexpr semin::point_t rectangle_center = {2.0, 1.0};
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 3.0;
  constexpr semin::point_t ring_center = {3.0, -2.0};
  constexpr double ring_outer_radius = 3.0;
  constexpr double ring_inner_radius = 1.0;
  constexpr semin::point_t xquare_center = {-1.0, 2.0};
  constexpr double xquare_diagonal = 4.0;
  constexpr std::size_t xquare_index = 1;
  constexpr int invalid_input = 1;
  constexpr int geometry_error = 2;
}

int main()
{
  try
  {
    semin::CompositeShape figures;
    figures.append(semin::Ring(ring_center, ring_outer_radius, ring_inner_radius));
    figures.preappend(semin::Rectangle(rectangle_center, rectangle_width, rectangle_height));
    figures.add(xquare_index, semin::Xquare(xquare_center, xquare_diagonal));
    semin::Shape * const shapes[] = {&figures.first(), &figures.get(xquare_index), &figures.last()};
    const char * const names[] = {"Rectangle", "Xquare", "Ring"};

    semin::printSummary("Before scaling", shapes, names, figures.size());

    semin::point_t scale_center = {};
    double factor = 0.0;
    if (!(std::cin >> scale_center.x >> scale_center.y >> factor))
    {
      std::cerr << "Expected two scale center coordinates and a positive factor\n";
      return invalid_input;
    }
    if (!std::isfinite(scale_center.x) || !std::isfinite(scale_center.y) || !std::isfinite(factor) || (factor <= 0.0))
    {
      std::cerr << "Scale coordinates must be finite and the factor must be positive\n";
      return invalid_input;
    }

    semin::scaleShapes(shapes, figures.size(), scale_center, factor);
    semin::printSummary("After scaling", shapes, names, figures.size());
  }
  catch (const std::overflow_error & error)
  {
    std::cerr << "Cannot scale the figures: " << error.what() << '\n';
    return invalid_input;
  }
  catch (const std::exception & error)
  {
    std::cerr << "Geometry error: " << error.what() << '\n';
    return geometry_error;
  }

  return 0;
}
