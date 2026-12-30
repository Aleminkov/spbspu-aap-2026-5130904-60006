#include "shape-operations.hpp"

#include <iostream>
#include <stdexcept>

#include "geometry.hpp"

namespace sergeev
{
  static void printFrame(std::ostream &out, const rectangle_t &frame);
  static void printShapes(std::ostream &out, const Shape *const *shapes, size_t count);
  static void scaleShapes(Shape *const *shapes, size_t count, const point_t &pos, double factor);
}

void sergeev::printFrame(std::ostream &out, const rectangle_t &frame)
{
  out << "x: " << frame.pos.x << ", y: " << frame.pos.y;
  out << ", width: " << frame.width << ", height: " << frame.height << '\n';
}

void sergeev::scaleShape(Shape &shape, const point_t &pos, double factor)
{
  if (!isFinite(pos) || !isPositive(factor))
  {
    throw std::invalid_argument("Invalid scaling parameters");
  }
  const point_t before = shape.getFrameRect().pos;
  shape.scale(factor);
  const point_t after = shape.getFrameRect().pos;
  const double dx = pos.x + (before.x - pos.x) * factor - after.x;
  const double dy = pos.y + (before.y - pos.y) * factor - after.y;
  shape.move(dx, dy);
}

void sergeev::printShapes(std::ostream &out, const Shape *const *shapes, size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("No shapes to print");
  }
  const rectangle_t first = shapes[0]->getFrameRect();
  const double half = 0.5;
  double min_x = first.pos.x - first.width * half;
  double max_x = first.pos.x + first.width * half;
  double min_y = first.pos.y - first.height * half;
  double max_y = first.pos.y + first.height * half;
  double total_area = 0;
  for (size_t i = 0; i < count; ++i)
  {
    const Shape &shape = *shapes[i];
    const double area = shape.getArea();
    const rectangle_t frame = shape.getFrameRect();
    if (!isPositive(area) || !isFinite(frame.pos) || !isPositive(frame.width) || !isPositive(frame.height))
    {
      throw std::overflow_error("Invalid shape dimensions or area");
    }
    total_area += area;
    const double left = frame.pos.x - frame.width * half;
    const double right = frame.pos.x + frame.width * half;
    const double bottom = frame.pos.y - frame.height * half;
    const double top = frame.pos.y + frame.height * half;

    if (left < min_x)
    {
      min_x = left;
    }
    if (right > max_x)
    {
      max_x = right;
    }
    if (bottom < min_y)
    {
      min_y = bottom;
    }
    if (top > max_y)
    {
      max_y = top;
    }
    out << "Shape " << i + 1 << " area: " << area << '\n';
    out << "Frame: ";
    printFrame(out, frame);
  }
  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t center{min_x + width * half, min_y + height * half};
  if (!isFinite(center) || !isPositive(width) || !isPositive(height) || !isPositive(total_area))
  {
    throw std::overflow_error("Invalid total frame or area");
  }
  out << "Total area: " << total_area << '\n';
  out << "Total frame: ";
  printFrame(out, {center, width, height});
}

void sergeev::scaleShapes(Shape *const *shapes, size_t count, const point_t &pos, double factor)
{
  for (size_t i = 0; i < count; ++i)
  {
    scaleShape(*shapes[i], pos, factor);
  }
}

int sergeev::runDemo(Shape *const *shapes, size_t count)
{
  std::cout << "Before scaling:\n";
  printShapes(std::cout, shapes, count);
  point_t pos{0, 0};
  double factor = 0;
  if (!(std::cin >> pos.x >> pos.y >> factor) || !isFinite(pos) || !isPositive(factor))
  {
    std::cerr << "Invalid scaling parameters\n";
    return 1;
  }
  scaleShapes(shapes, count, pos, factor);
  std::cout << "After scaling:\n";
  printShapes(std::cout, shapes, count);
  if (!std::cout)
  {
    std::cerr << "Output error\n";
    return 2;
  }
  return 0;
}
