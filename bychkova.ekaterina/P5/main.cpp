#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include "../common/diamond.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace {
  void printFrameRect(const bychkova::rectangle_t &frame)
  {
    std::cout << "frame: { x: " << frame.pos.x << ", y: " << frame.pos.y;
    std::cout << ", width: " << frame.width << ", height: " << frame.height << " }";
  }

  bychkova::rectangle_t overallFrameRect(bychkova::Shape *const *shapes, std::size_t count) noexcept
  {
    if (count == 0) {
      return bychkova::rectangle_t{{0.0f, 0.0f}, 0.0f, 0.0f};
    }

    constexpr float half_divisor = 2.0f;
    const bychkova::rectangle_t first = shapes[0]->getFrameRect();
    float min_x = first.pos.x - first.width / half_divisor;
    float max_x = first.pos.x + first.width / half_divisor;
    float min_y = first.pos.y - first.height / half_divisor;
    float max_y = first.pos.y + first.height / half_divisor;

    for (std::size_t i = 1; i < count; ++i) {
      const bychkova::rectangle_t frame = shapes[i]->getFrameRect();
      const float left = frame.pos.x - frame.width / half_divisor;
      const float right = frame.pos.x + frame.width / half_divisor;
      const float bottom = frame.pos.y - frame.height / half_divisor;
      const float top = frame.pos.y + frame.height / half_divisor;

      if (left < min_x) {
        min_x = left;
      }
      if (right > max_x) {
        max_x = right;
      }
      if (bottom < min_y) {
        min_y = bottom;
      }
      if (top > max_y) {
        max_y = top;
      }
    }

    const bychkova::point_t center{(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor};
    return bychkova::rectangle_t{center, max_x - min_x, max_y - min_y};
  }

  void printShapes(bychkova::Shape *const *shapes, std::size_t count)
  {
    constexpr std::size_t index_offset = 1;
    float total_area = 0.0f;

    for (std::size_t i = 0; i < count; ++i) {
      const bychkova::Shape &shape = *shapes[i];
      std::cout << "shape " << (i + index_offset) << ": area = " << shape.getArea() << ", ";
      printFrameRect(shape.getFrameRect());
      std::cout << "\n";
      total_area += shape.getArea();
    }

    std::cout << "total area = " << total_area << "\n";
    std::cout << "overall ";
    printFrameRect(overallFrameRect(shapes, count));
    std::cout << "\n";
  }

  void scaleRelativeTo(bychkova::Shape &shape, const bychkova::point_t &point, float coefficient)
  {
    const bychkova::rectangle_t before = shape.getFrameRect();
    shape.scale(coefficient);
    const bychkova::rectangle_t after = shape.getFrameRect();

    const bychkova::point_t target{
        point.x + (before.pos.x - point.x) * coefficient, point.y + (before.pos.y - point.y) * coefficient};
    shape.move(target.x - after.pos.x, target.y - after.pos.y);
  }

  void scaleAllRelativeTo(
      bychkova::Shape *const *shapes, std::size_t count, const bychkova::point_t &point, float coefficient)
  {
    for (std::size_t i = 0; i < count; ++i) {
      scaleRelativeTo(*shapes[i], point, coefficient);
    }
  }
}

int main()
{
  constexpr int error_exit_code = 1;

  constexpr bychkova::point_t rect1_pos{5.0f, -0.3f};
  constexpr float rect1_w = 10.0f;
  constexpr float rect1_h = 30.0f;
  bychkova::Rectangle rect1(rect1_pos, rect1_w, rect1_h);

  constexpr bychkova::point_t rect2_pos{1.2f, -2.14f};
  constexpr float rect2_w = 5.0f;
  constexpr float rect2_h = 12.25f;
  bychkova::Rectangle rect2(rect2_pos, rect2_w, rect2_h);

  constexpr bychkova::point_t polygon1_vertices[] = {{-2.0f, -1.0f}, {2.0f, -2.0f}, {3.0f, 1.0f}, {-1.0f, 2.0f}};
  constexpr std::size_t polygon1_count = sizeof(polygon1_vertices) / sizeof(polygon1_vertices[0]);
  bychkova::Polygon polygon1(polygon1_vertices, polygon1_count);

  constexpr float shift_dx = 10.0f;
  constexpr float shift_dy = 2.0f;
  bychkova::Polygon polygon2(polygon1);
  polygon2.move(shift_dx, shift_dy);

  constexpr bychkova::point_t diamond1_pos{-4.0f, 3.0f};
  constexpr float diamond1_h = 4.0f;
  constexpr float diamond1_v = 6.0f;
  bychkova::Diamond diamond1(diamond1_pos, diamond1_h, diamond1_v);

  constexpr bychkova::point_t diamond2_pos{6.0f, -3.0f};
  constexpr float diamond2_h = 8.0f;
  constexpr float diamond2_v = 3.0f;
  bychkova::Diamond diamond2(diamond2_pos, diamond2_h, diamond2_v);

  constexpr std::size_t shapes_count = 6;
  bychkova::Shape *const shapes[shapes_count] = {&rect1, &rect2, &polygon1, &polygon2, &diamond1, &diamond2};

  constexpr int output_precision = 3;
  std::cout << std::fixed << std::setprecision(output_precision);
  std::cout << "before scaling:\n";
  printShapes(shapes, shapes_count);

  float x = 0.0f;
  float y = 0.0f;
  float coefficient = 0.0f;

  std::cout << "enter point x, point y and scale coefficient: ";
  if (!(std::cin >> x >> y >> coefficient)) {
    std::cerr << "error: invalid input\n";
    return error_exit_code;
  }
  if (!std::isfinite(x) || !std::isfinite(y)) {
    std::cerr << "error: point coordinates must be finite\n";
    return error_exit_code;
  }
  if (!(coefficient > 0.0f) || !std::isfinite(coefficient)) {
    std::cerr << "error: scale coefficient must be positive and finite\n";
    return error_exit_code;
  }

  scaleAllRelativeTo(shapes, shapes_count, {x, y}, coefficient);

  std::cout << "after scaling relative to point (" << x << ", " << y << "):\n";
  printShapes(shapes, shapes_count);

  return 0;
}
