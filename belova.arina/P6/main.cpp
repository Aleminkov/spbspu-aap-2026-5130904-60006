#include "../common/composite-shape.hpp"

#include "../common/rectangle.hpp"

#include "../common/ellipse.hpp"

#include "../common/concave.hpp"

#include <cmath>
#include <cstddef>
#include <iomanip>

#include <iostream>
namespace {
  void printRectangle(const belova::rectangle_t &rectangle)
  {
    std::cout << "Width: " << rectangle.width << ", height: " << rectangle.height << ", center: (" << rectangle.pos.x
              << ", " << rectangle.pos.y << ")\n";
  }

  void printShapes(const belova::Composite &composite)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < composite.size(); ++i) {
      const belova::Shape &shape = composite.at(i);
      const double area = shape.getArea();
      total_area += area;

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << "Area: " << area << '\n';
      std::cout << "Frame rectangle: ";
      printRectangle(shape.getFrameRect());
    }

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Overall frame rectangle: ";
    printRectangle(composite.getFrameRect());
  }
}
int main()

{
  using namespace belova;
  constexpr double ZERO = 0.0;

  constexpr double ONE = 1.0;

  constexpr double TWO = 2.0;

  constexpr double THREE = 3.0;

  constexpr double FOUR = 4.0;

  const point_t center = {ZERO, ZERO};

  const Rectangle rectangle(FOUR, TWO, center);

  const Ellipse ellipse(THREE, TWO, center);

  const Concave concave({ONE, ONE}, {ZERO, ZERO}, {FOUR, ZERO}, {ZERO, FOUR});

  Composite composite;

  composite.append(rectangle);

  composite.append(ellipse);

  composite.preappend(concave);

  std::cout << std::fixed << std::setprecision(2);

  std::cout << "Shapes description without scaling:\n";
  printShapes(composite);
  point_t point = {};

  double coefficient = 0.0;

  if (!(std::cin >> point.x >> point.y >> coefficient) ||

      !std::isfinite(point.x) || !std::isfinite(point.y) ||

      !std::isfinite(coefficient) || coefficient <= 0.0) {
    std::cerr << "Error: invalid scaling parameters\n";

    return 1;
  }

  composite.move(point);

  composite.scale(coefficient);

  std::cout << "\nShapes description after scaling:\n";
  printShapes(composite);

  const Composite copy(composite);

  std::cout << "Copy size: " << copy.size() << '\n';

  composite.remove(1);

  std::cout << "Size after remove: " << composite.size() << '\n';

  return 0;
}
