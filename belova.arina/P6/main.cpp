#include "composite.hpp"
#include "rectangle.hpp"
#include "ellipse.hpp"
#include "concave.hpp"

#include <iostream>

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

  std::cout << "Composite size: " << composite.size() << '\n';
  std::cout << "Composite area: " << composite.getArea() << '\n';

  const rectangle_t frame = composite.getFrameRect();

  std::cout << "Frame width: " << frame.width << '\n';
  std::cout << "Frame height: " << frame.height << '\n';

  composite.move(TWO, THREE);

  const rectangle_t movedFrame = composite.getFrameRect();

  std::cout << "New center: " << movedFrame.pos.x << ' ' << movedFrame.pos.y << '\n';

  const Composite copy(composite);

  std::cout << "Copy size: " << copy.size() << '\n';

  composite.remove(1);

  std::cout << "Size after remove: " << composite.size() << '\n';

  return 0;
}
