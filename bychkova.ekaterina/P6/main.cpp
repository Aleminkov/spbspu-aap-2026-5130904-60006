#include "composite-shape.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace {
  constexpr float HALF_DIVISOR = 2.0f;
  constexpr int ERROR_EXIT_CODE = 1;

  void printFrameRect(const bychkova::rectangle_t& frame)
  {
    std::cout << "frame: { x: " << frame.pos.x << ", y: " << frame.pos.y << ", width: " << frame.width
              << ", height: " << frame.height << " }";
  }

  bychkova::rectangle_t overallFrameRect(const bychkova::CompositeShape& shapes) noexcept
  {
    if (shapes.empty()) {
      return bychkova::rectangle_t{{0.0f, 0.0f}, 0.0f, 0.0f};
    }

    const bychkova::rectangle_t first = shapes.first().getFrameRect();
    float min_x = first.pos.x - first.width / HALF_DIVISOR;
    float max_x = first.pos.x + first.width / HALF_DIVISOR;
    float min_y = first.pos.y - first.height / HALF_DIVISOR;
    float max_y = first.pos.y + first.height / HALF_DIVISOR;

    for (std::size_t i = 1; i < shapes.size(); ++i) {
      const bychkova::rectangle_t frame = shapes.get(i).getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / HALF_DIVISOR);
      max_x = std::max(max_x, frame.pos.x + frame.width / HALF_DIVISOR);
      min_y = std::min(min_y, frame.pos.y - frame.height / HALF_DIVISOR);
      max_y = std::max(max_y, frame.pos.y + frame.height / HALF_DIVISOR);
    }

    return bychkova::rectangle_t{
        {(min_x + max_x) / HALF_DIVISOR, (min_y + max_y) / HALF_DIVISOR}, max_x - min_x, max_y - min_y};
  }

  void printShapes(const bychkova::CompositeShape& shapes)
  {
    float total_area = 0.0f;
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const bychkova::Shape& shape = shapes.get(i);
      const float area = shape.getArea();
      total_area += area;

      std::cout << "shape[" << i << "]: area = " << area << ", ";
      printFrameRect(shape.getFrameRect());
      std::cout << '\n';
    }

    std::cout << "total area = " << total_area << '\n';
    std::cout << "overall ";
    printFrameRect(overallFrameRect(shapes));
    std::cout << '\n';
  }

  void scaleAllRelativeTo(bychkova::CompositeShape& shapes, bychkova::point_t center, float coefficient)
  {
    if (!(coefficient > 0.0f)) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      bychkova::Shape& shape = shapes.get(i);
      const bychkova::point_t pos = shape.getFrameRect().pos;
      shape.move(center);
      shape.scale(coefficient);
      const float dx = (pos.x - center.x) * coefficient;
      const float dy = (pos.y - center.y) * coefficient;
      shape.move(dx, dy);
    }
  }
}

int main()
{
  try {
    const bychkova::Rectangle rect{{1.0f, 2.0f}, 4.0f, 6.0f};
    const bychkova::Diamond diamond{{-2.0f, 3.0f}, 4.0f, 2.0f};
    const bychkova::point_t vertices[] = {{0.0f, 0.0f}, {4.0f, 0.0f}, {0.0f, 3.0f}};
    const std::size_t vertices_count = sizeof(vertices) / sizeof(vertices[0]);
    const bychkova::Polygon polygon{vertices, vertices_count};

    bychkova::CompositeShape shapes;
    shapes.append(&rect);
    shapes.append(&diamond);
    shapes.preappend(&polygon);

    std::cout << "Before scaling:\n";
    printShapes(shapes);

    bychkova::point_t scale_center{0.0f, 0.0f};
    float scale_coeff = 0.0f;
    if (!(std::cin >> scale_center.x >> scale_center.y >> scale_coeff)) {
      std::cerr << "Invalid scaling parameters\n";
      return ERROR_EXIT_CODE;
    }

    scaleAllRelativeTo(shapes, scale_center, scale_coeff);

    std::cout << "After scaling:\n";
    printShapes(shapes);

    bychkova::CompositeShape copy_shapes(shapes);
    bychkova::CompositeShape moved_shapes(std::move(copy_shapes));
    moved_shapes.dropFirst();
    moved_shapes.dropLast();
    moved_shapes.shrink();

    std::cout << "After copy, move, dropFirst, dropLast, shrink (size = "

              << moved_shapes.size() << ", capacity = " << moved_shapes.capacity() << "):\n";
    printShapes(moved_shapes);
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return ERROR_EXIT_CODE;
  }

  return 0;
}
