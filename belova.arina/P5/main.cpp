#include "concave.hpp"
#include "ellipse.hpp"
#include "rectangle.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

namespace {
  constexpr std::size_t SHAPE_COUNT = 6;

  void scaleShapes(
      const std::array< belova::Shape *, SHAPE_COUNT > &shapes, const belova::point_t &point, double coefficient)
  {
    for (belova::Shape *shape : shapes) {
      belova::point_t center = {};

      if (auto *rectangle = dynamic_cast< belova::Rectangle * >(shape)) {
        center = rectangle->getCenter();
      } else if (auto *ellipse = dynamic_cast< belova::Ellipse * >(shape)) {
        center = ellipse->getCenter();
      } else if (auto *concave = dynamic_cast< belova::Concave * >(shape)) {
        center = concave->getCenter();
      }

      shape->move(point.x + (center.x - point.x) * coefficient, point.y + (center.y - point.y) * coefficient);
      shape->scale(coefficient);
    }
  }
  void printRectangle(const belova::rectangle_t &rectangle)
  {
    std::cout << "Width: " << rectangle.width << ", height: " << rectangle.height << ", center: (" << rectangle.pos.x
              << ", " << rectangle.pos.y << ")\n";
  }

  belova::rectangle_t getOverallFrameRect(const std::array< belova::Shape *, SHAPE_COUNT > &shapes)
  {
    const belova::rectangle_t first = shapes[0]->getFrameRect();

    double min_x = first.pos.x - first.width / 2.0;
    double max_x = first.pos.x + first.width / 2.0;
    double min_y = first.pos.y - first.height / 2.0;
    double max_y = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < SHAPE_COUNT; ++i) {
      const belova::rectangle_t frame = shapes[i]->getFrameRect();

      min_x = std::min(min_x, frame.pos.x - frame.width / 2.0);
      max_x = std::max(max_x, frame.pos.x + frame.width / 2.0);
      min_y = std::min(min_y, frame.pos.y - frame.height / 2.0);
      max_y = std::max(max_y, frame.pos.y + frame.height / 2.0);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
  }

  void printShapes(const std::array< belova::Shape *, SHAPE_COUNT > &shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < SHAPE_COUNT; ++i) {
      const double area = shapes[i]->getArea();
      total_area += area;

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << "Area: " << area << '\n';
      std::cout << "Frame rectangle: ";
      printRectangle(shapes[i]->getFrameRect());
    }

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Overall frame rectangle: ";
    printRectangle(getOverallFrameRect(shapes));
  }
}

int main()
{
  belova::Rectangle rectangle1(4.0, 2.0, {1.0, 2.0});
  belova::Rectangle rectangle2(3.0, 5.0, {6.0, 4.0});

  belova::Ellipse ellipse1(3.0, 2.0, {10.0, 3.0});
  belova::Ellipse ellipse2(2.0, 4.0, {15.0, 5.0});

  belova::Concave concave1({2.0, 1.0}, {0.0, 0.0}, {4.0, 0.0}, {4.0, 4.0});
  belova::Concave concave2({8.0, 2.0}, {6.0, 1.0}, {10.0, 1.0}, {10.0, 5.0});

  std::array< belova::Shape *, SHAPE_COUNT > shapes
      = {&rectangle1, &rectangle2, &ellipse1, &ellipse2, &concave1, &concave2};

  std::cout << std::fixed << std::setprecision(2);

  std::cout << "Before scaling:\n";
  printShapes(shapes);

  belova::point_t point = {};
  double coefficient = 0.0;

  std::cout << "\nEnter scaling point (x y) and coefficient:\n";

  if (!(std::cin >> point.x >> point.y >> coefficient) || !std::isfinite(point.x) || !std::isfinite(point.y)
      || !std::isfinite(coefficient) || coefficient <= 0.0) {
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  scaleShapes(shapes, point, coefficient);

  std::cout << "\nAfter scaling:\n";
  printShapes(shapes);

  return 0;
}
