#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "../common/shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/regular.hpp"
#include "../common/shapes/ring.hpp"

namespace chizhova
{
  namespace
  {
    struct Bounds
    {
      double left;
      double right;
      double bottom;
      double top;
    };

    Bounds getBounds(const rectangle_t& frame)
    {
      const double half_width = frame.width / 2.0;
      const double half_height = frame.height / 2.0;
      return {detail::finiteResult(frame.pos.x - half_width), detail::finiteResult(frame.pos.x + half_width),
          detail::finiteResult(frame.pos.y - half_height), detail::finiteResult(frame.pos.y + half_height)};
    }

    void printFrame(std::ostream& out, const rectangle_t& frame)
    {
      out << "frame center = (" << frame.pos.x << ", " << frame.pos.y << "), width = " << frame.width
          << ", height = " << frame.height << '\n';
    }

    point_t getCenter(Shape& shape)
    {
      const point_t frame_center = shape.getFrameRect().pos;

      shape.move({0.0, 0.0});
      const point_t offset = shape.getFrameRect().pos;
      const point_t center = {frame_center.x - offset.x, frame_center.y - offset.y};
      shape.move(center);
      return center;
    }

    double scaledCoordinate(double value, double pivot, double factor)
    {
      if (factor < 1.0)
      {
        return std::fma(factor, value, (1.0 - factor) * pivot);
      }
      return detail::finiteResult(std::fma(factor - 1.0, value - pivot, value));
    }

    double getTotalArea(const Shape* const shapes[], std::size_t count)
    {
      double total_area = 0.0;
      for (std::size_t i = 0; i < count; ++i)
      {
        total_area += shapes[i]->getArea();
      }
      return detail::finiteResult(total_area);
    }

    rectangle_t getGroupFrame(const Shape* const shapes[], std::size_t count)
    {
      if (count == 0)
      {
        throw std::invalid_argument("The group must contain at least one shape.");
      }

      Bounds group = getBounds(shapes[0]->getFrameRect());
      for (std::size_t i = 1; i < count; ++i)
      {
        const Bounds bounds = getBounds(shapes[i]->getFrameRect());
        group.left = std::min(group.left, bounds.left);
        group.right = std::max(group.right, bounds.right);
        group.bottom = std::min(group.bottom, bounds.bottom);
        group.top = std::max(group.top, bounds.top);
      }

      const double width = detail::finiteResult(group.right - group.left);
      const double height = detail::finiteResult(group.top - group.bottom);
      constexpr double half = 0.5;
      return {width, height, {group.left + width * half, group.bottom + height * half}};
    }

    void scaleShapes(Shape* const shapes[], std::size_t count, const point_t& pivot, double factor)
    {
      detail::validatePoint(pivot);
      detail::validatePositive(factor, "The scale factor must be positive and finite.");
      if (factor == 1.0)
      {
        return;
      }

      for (std::size_t i = 0; i < count; ++i)
      {
        Shape& shape = *shapes[i];
        const point_t center = getCenter(shape);
        const double new_x = scaledCoordinate(center.x, pivot.x, factor);
        const double new_y = scaledCoordinate(center.y, pivot.y, factor);
        shape.scale(factor);
        shape.move({new_x, new_y});
      }
    }

    void printSummary(
        std::ostream& out, const char* title, const Shape* const shapes[], const char* const names[], std::size_t count)
    {
      const double area = getTotalArea(shapes, count);
      const rectangle_t frame = getGroupFrame(shapes, count);

      out << title << '\n';
      for (std::size_t i = 0; i < count; ++i)
      {
        out << names[i] << ": area = " << shapes[i]->getArea() << ", ";
        printFrame(out, shapes[i]->getFrameRect());
      }
      out << "Total area = " << area << '\n';
      out << "Group ";
      printFrame(out, frame);
    }

    double readNumber(std::istream& input)
    {
      std::string token;
      if (!(input >> token))
      {
        throw std::invalid_argument("Enter two coordinates and a positive scale factor.");
      }
      std::istringstream number_input(token);
      double value = 0.0;
      if (!(number_input >> value) || !number_input.eof())
      {
        throw std::invalid_argument("Invalid numeric input.");
      }
      return value;
    }
  }
}

int main()
{
  try
  {
    constexpr chizhova::rectangle_t sample_rectangle = {4.0, 3.0, {2.0, 1.0}};
    constexpr chizhova::point_t polygon_center = {-2.0, 3.0};
    constexpr double polygon_vertices = 5.0;
    constexpr chizhova::point_t ring_center = {3.0, -2.0};
    constexpr double outer_radius = 3.0;
    constexpr double inner_radius = 1.0;
    constexpr int output_precision = 6;

    chizhova::Rectangle rectangle(sample_rectangle.pos, sample_rectangle.width, sample_rectangle.height);
    chizhova::Regular regular(polygon_center, polygon_vertices);
    chizhova::Ring ring(ring_center, outer_radius, inner_radius);

    chizhova::Shape* const shapes[] = {&rectangle, &regular, &ring};
    const char* const names[] = {"Rectangle", "Regular", "Ring"};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::setprecision(output_precision);
    chizhova::printSummary(std::cout, "Before scaling", shapes, names, count);

    std::cout << "Enter the scaling center (x y) and factor:\n";
    const chizhova::point_t pivot = {chizhova::readNumber(std::cin), chizhova::readNumber(std::cin)};
    const double factor = chizhova::readNumber(std::cin);

    chizhova::scaleShapes(shapes, count, pivot, factor);
    chizhova::printSummary(std::cout, "After scaling", shapes, names, count);
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 2;
  }
  return 0;
}
