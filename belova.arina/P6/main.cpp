#include "composite.hpp"

#include "rectangle.hpp"

#include "ellipse.hpp"

#include "concave.hpp"

#include <cmath>

#include <iostream>

int main()

{
  using namespace belova;

  point_t point = {};

  double coefficient = 0.0;

  if (!(std::cin >> point.x >> point.y >> coefficient) ||

      !std::isfinite(point.x) || !std::isfinite(point.y) ||

      !std::isfinite(coefficient) || coefficient <= 0.0) {
    std::cerr << "Error: invalid scaling parameters\n";

    return 1;
  }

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

  std::cout << "Composite size: " << composite.size() << '\n';

  std::cout << "Composite area: " << composite.getArea() << '\n';

  const rectangle_t frame = composite.getFrameRect();

  std::cout << "Frame width: " << frame.width << '\n';

  std::cout << "Frame height: " << frame.height << '\n';

  composite.move(point);

  composite.scale(coefficient);

  const rectangle_t movedFrame = composite.getFrameRect();

  std::cout << "New center: " << movedFrame.pos.x << ' ' << movedFrame.pos.y << '\n';

  const Composite copy(composite);

  std::cout << "Copy size: " << copy.size() << '\n';

  composite.remove(1);

  std::cout << "Size after remove: " << composite.size() << '\n';

  return 0;
}
