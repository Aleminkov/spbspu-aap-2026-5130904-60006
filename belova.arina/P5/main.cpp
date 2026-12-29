#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

namespace {
  constexpr double TWO = 2.0;
  constexpr double THREE = 3.0;
  constexpr double FOUR = 4.0;
  constexpr double FIVE = 5.0;
  constexpr double SIX = 6.0;
  constexpr double EIGHT = 8.0;
  constexpr double TEN = 10.0;
  constexpr double FIFTEEN = 15.0;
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

    double min_x = first.pos.x - first.width / TWO;
    double max_x = first.pos.x + first.width / TWO;
    double min_y = first.pos.y - first.height / TWO;
    double max_y = first.pos.y + first.height / TWO;

    for (std::size_t i = 1; i < SHAPE_COUNT; ++i) {
      const belova::rectangle_t frame = shapes[i]->getFrameRect();

      min_x = std::min(min_x, frame.pos.x - frame.width / TWO);
      max_x = std::max(max_x, frame.pos.x + frame.width / TWO);
      min_y = std::min(min_y, frame.pos.y - frame.height / TWO);
      max_y = std::max(max_y, frame.pos.y + frame.height / TWO);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / TWO, (min_y + max_y) / TWO}};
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
  belova::Rectangle rectangle1(FOUR, TWO, {1.0, TWO});
  belova::Rectangle rectangle2(THREE, FIVE, {SIX, FOUR});

  belova::Ellipse ellipse1(THREE, TWO, {TEN, THREE});
  belova::Ellipse ellipse2(TWO, FOUR, {FIFTEEN, FIVE});

  belova::Concave concave1({TWO, 1.0}, {0.0, 0.0}, {FOUR, 0.0}, {FOUR, FOUR});
  belova::Concave concave2({EIGHT, TWO}, {SIX, 1.0}, {TEN, 1.0}, {TEN, FIVE});

  const std::array< belova::Shape *, SHAPE_COUNT > shapes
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
