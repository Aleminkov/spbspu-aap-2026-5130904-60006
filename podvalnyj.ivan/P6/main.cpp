#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include "../common/composite-shape.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"

namespace podvalnyj
{
  const int ERROR_INPUT = 1;
  const rectangle_t RECTANGLE_FRAME = {{2.0, 1.0}, 4.0, 2.0};
  const point_t TRIANGLE_FIRST = {0.0, 0.0};
  const point_t TRIANGLE_SECOND = {6.0, 0.0};
  const point_t TRIANGLE_THIRD = {0.0, 3.0};
  const point_t ELLIPSE_CENTER = {-3.0, 2.0};
  const double ELLIPSE_RADIUS_X = 2.0;
  const double ELLIPSE_RADIUS_Y = 1.0;

  void printResult(std::ostream & output, double area, const rectangle_t & frame)
  {
    output << area << ' ' << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height << '\n';
  }

  rectangle_t uniteFrames(const rectangle_t & first, const rectangle_t & second)
  {
    const double left = std::min(first.pos.x - first.width / 2, second.pos.x - second.width / 2);
    const double right = std::max(first.pos.x + first.width / 2, second.pos.x + second.width / 2);
    const double bottom = std::min(first.pos.y - first.height / 2, second.pos.y - second.height / 2);
    const double top = std::max(first.pos.y + first.height / 2, second.pos.y + second.height / 2);
    return {{(left + right) / 2, (bottom + top) / 2}, right - left, top - bottom};
  }

  void printComposition(std::ostream & output, const CompositeShape & shapes)
  {
    double total = 0.0;
    rectangle_t bounds = {};
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape & shape = shapes.get(i);
      const double area = shape.getArea();
      const rectangle_t frame = shape.getFrameRect();
      printResult(output, area, frame);
      total += area;
      bounds = i == 0 ? frame : uniteFrames(bounds, frame);
    }
    printResult(output, total, bounds);
  }

  void scaleComposition(CompositeShape & shapes, point_t pivot, double factor)
  {
    if (factor == 1.0)
    {
      return;
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape & shape = shapes.get(i);
      const point_t frame = shape.getFrameRect().pos;
      shape.move({0.0, 0.0});
      const point_t offset = shape.getFrameRect().pos;
      const point_t center = {frame.x - offset.x, frame.y - offset.y};
      shape.scale(factor);
      shape.move(pivot.x + (center.x - pivot.x) * factor, pivot.y + (center.y - pivot.y) * factor);
    }
  }

  bool readParameters(std::istream & input, point_t & pivot, double & factor)
  {
    if (!(input >> pivot.x >> pivot.y >> factor))
    {
      return false;
    }
    if (!std::isfinite(pivot.x) || !std::isfinite(pivot.y) || !std::isfinite(factor) || factor <= 0.0)
    {
      return false;
    }
    char extra = '\0';
    return !(input >> extra) && input.eof() && !input.bad();
  }

  int runDemo(std::istream & input, std::ostream & output, std::ostream & errors)
  {
    const Rectangle rectangle(RECTANGLE_FRAME.pos, RECTANGLE_FRAME.width, RECTANGLE_FRAME.height);
    const Triangle triangle(TRIANGLE_FIRST, TRIANGLE_SECOND, TRIANGLE_THIRD);
    const Ellipse ellipse(ELLIPSE_CENTER, ELLIPSE_RADIUS_X, ELLIPSE_RADIUS_Y);
    CompositeShape shapes;
    shapes.append(rectangle);
    shapes.append(triangle);
    shapes.append(ellipse);

    printComposition(output, shapes);
    point_t pivot = {};
    double factor = 0.0;
    if (!readParameters(input, pivot, factor))
    {
      errors << "Error: invalid scaling parameters\n";
      return ERROR_INPUT;
    }
    scaleComposition(shapes, pivot, factor);
    printComposition(output, shapes);
    return 0;
  }
}

int main()
{
  return podvalnyj::runDemo(std::cin, std::cout, std::cerr);
}
