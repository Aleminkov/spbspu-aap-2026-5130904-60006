#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "../common/concave.hpp"

namespace zorin {
  void printFrame(const rectangle_t & r)
  {
    std::cout << r.pos.x << ' ' << r.pos.y << ' ' << r.width << ' ' << r.height << '\n';
  }

  rectangle_t totalFrame(const CompositeShape & shapes)
  {
    const rectangle_t first = shapes.first().getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (size_t i = 1; i < shapes.size(); ++i) {
      const rectangle_t r = shapes.get(i).getFrameRect();
      left = std::min(left, r.pos.x - r.width / 2);
      right = std::max(right, r.pos.x + r.width / 2);
      bottom = std::min(bottom, r.pos.y - r.height / 2);
      top = std::max(top, r.pos.y + r.height / 2);
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printShapes(const CompositeShape & shapes)
  {
    double sum = 0;
    for (size_t i = 0; i < shapes.size(); ++i) {
      const double area = shapes.get(i).getArea();
      sum += area;
      std::cout << area << '\n';
      printFrame(shapes.get(i).getFrameRect());
    }
    std::cout << sum << '\n';
    printFrame(totalFrame(shapes));
  }

  void scaleAll(CompositeShape & shapes, const point_t & p, double k)
  {
    for (size_t i = 0; i < shapes.size(); ++i) {
      Shape & shape = shapes.get(i);
      const point_t before = shape.getFrameRect().pos;
      const point_t target = {p.x + (before.x - p.x) * k, p.y + (before.y - p.y) * k};
      shape.scale(k);
      const point_t after = shape.getFrameRect().pos;
      shape.move(target.x - after.x, target.y - after.y);
    }
  }
}

int main()
{
  try {
    const double outerX = 5;
    const double innerX = 6;
    const zorin::Rectangle rect({0, 0}, 4, 2);
    const zorin::Rubber rubber({outerX, 0}, 3, {innerX, 0}, 1);
    const zorin::Concave concave({0, 0}, {4, 0}, {1, 1}, {0, 4});
    zorin::CompositeShape shapes;
    shapes.append(rubber);
    shapes.preappend(rect);
    shapes.add(shapes.size(), concave);
    zorin::printShapes(shapes);
    zorin::point_t p = {0, 0};
    double k = 0;
    if (!(std::cin >> p.x >> p.y >> k) || !std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(k) || k <= 0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }
    zorin::scaleAll(shapes, p, k);
    zorin::printShapes(shapes);
  } catch (const std::exception & e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
