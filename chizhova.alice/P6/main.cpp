#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include "../common/composite-shape.hpp"
#include "../common/shape-utilities.hpp"

int main()
{
  try
  {
    const chizhova::DemoShapes samples;

    chizhova::CompositeShape polygons;
    polygons.append(samples.regular);

    chizhova::CompositeShape figures;
    figures.append(polygons);
    figures.preappend(samples.rectangle);
    figures.merge(polygons);
    figures.append(samples.ring);

    chizhova::PolymorphicCompositeShape inner;
    inner.append(samples.ring);
    inner.append(samples.rectangle);

    chizhova::PolymorphicCompositeShape outer;
    outer.append(samples.regular);
    outer.append(static_cast< const chizhova::Shape& >(inner));
    figures.append(static_cast< const chizhova::Shape& >(outer));

    chizhova::Shape* const shapes[] = {&figures.first(), &figures.at(1), &figures.at(2), &figures.last()};
    const char* const names[] = {"Rectangle", "Regular", "Ring", "CompositeShape"};
    constexpr std::size_t count = sizeof(shapes) / sizeof(shapes[0]);
    chizhova::runScalingDemo(std::cin, std::cout, shapes, names, count);
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what() << '\n';
    return chizhova::invalid_input;
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return chizhova::execution_error;
  }
  return chizhova::success;
}
