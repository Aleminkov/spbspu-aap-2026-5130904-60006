#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "../common/concave.hpp"

namespace zorin {
  void printFrame(const rectangle_t & r)
  {
    std::cout << r.pos.x << ' ' << r.pos.y << ' ' << r.width << ' ' << r.height << '\n';
  }

  rectangle_t totalFrame(Shape * const * shapes, size_t n)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (size_t i = 1; i < n; ++i) {
      const rectangle_t r = shapes[i]->getFrameRect();
      left = std::min(left, r.pos.x - r.width / 2);
      right = std::max(right, r.pos.x + r.width / 2);
      bottom = std::min(bottom, r.pos.y - r.height / 2);
      top = std::max(top, r.pos.y + r.height / 2);
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printShapes(Shape * const * shapes, size_t n)
  {
    double sum = 0;
    for (size_t i = 0; i < n; ++i) {
      const double area = shapes[i]->getArea();
      sum += area;
      std::cout << area << '\n';
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << sum << '\n';
    printFrame(totalFrame(shapes, n));
  }

  void scaleAll(Shape * const * shapes, size_t n, const point_t & p, double k)
  {
    for (size_t i = 0; i < n; ++i) {
      const point_t before = shapes[i]->getFrameRect().pos;
      const point_t target = {p.x + (before.x - p.x) * k, p.y + (before.y - p.y) * k};
      shapes[i]->scale(k);
      const point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->move(target.x - after.x, target.y - after.y);
    }
  }
}

int main()
{
  try {
    zorin::Rectangle rect({0, 0}, 4, 2);
    const double outerX = 5;
    const double innerX = 6;
    zorin::Rubber rubber({outerX, 0}, 3, {innerX, 0}, 1);
    zorin::Concave concave({0, 0}, {4, 0}, {1, 1}, {0, 4});
    zorin::Shape * shapes[] = {&rect, &rubber, &concave};
    const size_t n = sizeof(shapes) / sizeof(shapes[0]);
    zorin::printShapes(shapes, n);
    zorin::point_t p = {0, 0};
    double k = 0;
    if (!(std::cin >> p.x >> p.y >> k) || !std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(k) || k <= 0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }
    zorin::scaleAll(shapes, n, p, k);
    zorin::printShapes(shapes, n);
  } catch (const std::exception & e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
