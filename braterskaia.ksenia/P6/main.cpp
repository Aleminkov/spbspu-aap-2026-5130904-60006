#include <iostream>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/rubber.hpp"
#include "composite-shape.hpp"

namespace braterskaia
{
  const int ERR_INPUT = 1;
  void scaleAll(CompositeShape& composite, const point_t& anchor, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Error: scale coefficient must be positive");
    }
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      Shape& shape = composite.at(i);
      const point_t old_center = shape.getFrameRect().pos;
      const double dx = anchor.x - old_center.x;
      const double dy = anchor.y - old_center.y;
      shape.move(anchor);
      shape.scale(k);
      shape.move(-dx * k, -dy * k);
    }
  }

  double getTotalArea(const CompositeShape& composite)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      total += composite.at(i).getArea();
    }
    return total;
  }

  rectangle_t getTotalFrameRect(const CompositeShape& composite)
  {
    if (composite.empty())
    {
      return {{0.0, 0.0}, 0.0, 0.0};
    }
    const double half = 0.5;
    const rectangle_t first = composite.at(0).getFrameRect();
    double min_x = first.pos.x - first.width * half;
    double max_x = first.pos.x + first.width * half;
    double min_y = first.pos.y - first.height * half;
    double max_y = first.pos.y + first.height * half;
    for (std::size_t i = 1; i < composite.size(); ++i)
    {
      const rectangle_t rect = composite.at(i).getFrameRect();
      const double left = rect.pos.x - rect.width * half;
      const double right = rect.pos.x + rect.width * half;
      const double bottom = rect.pos.y - rect.height * half;
      const double top = rect.pos.y + rect.height * half;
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
    }
    const double width = max_x - min_x;
    const double height = max_y - min_y;
    return {{min_x + width * half, min_y + height * half}, width, height};
  }

  void printReport(const CompositeShape& composite)
  {
    std::cout << "CompositeShape: count=" << composite.size() << '\n';
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      const Shape& shape = composite.at(i);
      const rectangle_t rect = shape.getFrameRect();
      std::cout << "  Shape " << i << ": area=" << shape.getArea() << ',';
      std::cout << " frame pos=(" << rect.pos.x << ", " << rect.pos.y << ')';
      std::cout << ", w=" << rect.width << ", h=" << rect.height << '\n';
    }
    std::cout << "Total area: " << getTotalArea(composite) << '\n';
    const rectangle_t total = getTotalFrameRect(composite);
    std::cout << "Total frame: pos=(" << total.pos.x << ", " << total.pos.y << ')';
    std::cout << ", w=" << total.width << ", h=" << total.height << '\n';
  }
}

int main()
{
  using namespace braterskaia;

  const double rect_w = 4.0;
  const double rect_h = 2.0;
  const double sq_x = 2.0;
  const double sq_y = 2.0;
  const double sq_side = 2.0;
  const double rub_outer = 5.0;
  const double rub_inner = 1.0;
  const double rub_offset = 1.0;

  try
  {
    CompositeShape composite;
    composite.append(Rectangle({0.0, 0.0}, rect_w, rect_h));
    composite.preappend(Square({sq_x, sq_y}, sq_side));
    composite.add(1, Rubber({0.0, 0.0}, rub_outer, rub_inner, {rub_offset, 0.0}));

    std::cout << "--- Before scaling ---\n";
    printReport(composite);

    point_t anchor = {0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter anchor (x y) and scale coefficient k: ";
    if (!(std::cin >> anchor.x >> anchor.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      return ERR_INPUT;
    }
    if (k <= 0.0)
    {
      std::cerr << "Error: scale coefficient must be positive\n";
      return ERR_INPUT;
    }

    scaleAll(composite, anchor, k);

    std::cout << "\n--- After scaling ---\n";
    printReport(composite);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Exception: " << e.what() << '\n';
    return ERR_INPUT;
  }
  return 0;
}
