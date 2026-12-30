#include <iostream>
#include <stdexcept>
#include <cmath>
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/rubber.hpp"

namespace braterskaia
{
  const std::size_t SHAPES_COUNT = 3;
  const double HALF = 0.5;
  const int ERR_INPUT = 1;

  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      return {{0.0, 0.0}, 0.0, 0.0};
    }
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width * HALF;
    double max_x = first.pos.x + first.width * HALF;
    double min_y = first.pos.y - first.height * HALF;
    double max_y = first.pos.y + first.height * HALF;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();
      const double left = rect.pos.x - rect.width * HALF;
      const double right = rect.pos.x + rect.width * HALF;
      const double bottom = rect.pos.y - rect.height * HALF;
      const double top = rect.pos.y + rect.height * HALF;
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
    return {{min_x + width * HALF, min_y + height * HALF}, width, height};
  }

  void printReport(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const Shape* const shape = shapes[i];
      const rectangle_t rect = shape->getFrameRect();
      const double area = shape->getArea();
      total_area += area;
      std::cout << "Shape " << i + 1 << ": area=" << area;
      std::cout << ", frame pos=(" << rect.pos.x << ", " << rect.pos.y;
      std::cout << "), w=" << rect.width << ", h=" << rect.height << '\n';
    }
    std::cout << "Total area: " << total_area << '\n';

    const rectangle_t total_frame = getTotalFrameRect(shapes, count);
    std::cout << "Total frame: pos=(" << total_frame.pos.x << ", " << total_frame.pos.y;
    std::cout << "), w=" << total_frame.width << ", h=" << total_frame.height << '\n';
  }

  void scaleShape(Shape* shape, const point_t& anchor, double k)
  {
    const rectangle_t frame = shape->getFrameRect();
    const double dx = anchor.x - frame.pos.x;
    const double dy = anchor.y - frame.pos.y;
    shape->move(anchor);
    shape->scale(k);
    shape->move(-dx * k, -dy * k);
  }

  void scaleAll(Shape* const* shapes, std::size_t count, const point_t& anchor, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleShape(shapes[i], anchor, k);
    }
  }

  void clearShapes(Shape** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }
}

int main()
{
  using namespace braterskaia;

  Shape* shapes[SHAPES_COUNT] = {nullptr, nullptr, nullptr};

  const point_t rect_pos = {0.0, 0.0};
  const double rect_w = 4.0;
  const double rect_h = 2.0;

  const point_t sq_pos = {2.0, 2.0};
  const double sq_side = 2.0;

  const point_t rub_center = {0.0, 0.0};
  const double rub_outer = 5.0;
  const double rub_inner = 1.0;
  const point_t rub_offset = {1.0, 0.0};

  try
  {
    shapes[0] = new Rectangle(rect_pos, rect_w, rect_h);
    shapes[1] = new Square(sq_pos, sq_side);
    shapes[2] = new Rubber(rub_center, rub_outer, rub_inner, rub_offset);

    std::cout << "--- Before scaling ---\n";
    printReport(shapes, SHAPES_COUNT);

    point_t anchor = {0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter anchor (x y) and scale coefficient k: ";
    if (!(std::cin >> anchor.x >> anchor.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      clearShapes(shapes, SHAPES_COUNT);
      return ERR_INPUT;
    }
    if (k <= 0.0)
    {
      std::cerr << "Error: scale coefficient must be positive\n";
      clearShapes(shapes, SHAPES_COUNT);
      return ERR_INPUT;
    }

    scaleAll(shapes, SHAPES_COUNT, anchor, k);

    std::cout << "\n--- After scaling ---\n";
    printReport(shapes, SHAPES_COUNT);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Error: memory allocation failed\n";
    clearShapes(shapes, SHAPES_COUNT);
    return ERR_INPUT;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Exception: " << e.what() << '\n';
    clearShapes(shapes, SHAPES_COUNT);
    return ERR_INPUT;
  }

  clearShapes(shapes, SHAPES_COUNT);
  return 0;
}
