#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/complexquad.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/shape.hpp"

namespace {
  constexpr double RECT_WIDTH = 4.0;
  constexpr double RECT_HEIGHT = 2.0;
  constexpr double RECT_COORD = 5.0;
  constexpr double RECT2_TOP_RIGHT_X = -1.0;
  constexpr double RECT2_TOP_RIGHT_Y = -3.0;
  constexpr double QUAD_COORD = 4.0;
  constexpr double POLYGON_CENTER = 10.0;
  constexpr double POLYGON_RADIUS = 3.0;
  constexpr double HALF = 2.0;
  constexpr int POLYGON_VERTICES = 6;
  constexpr int OUTPUT_PRECISION = 3;

  usanov::point_t centerOf(const usanov::Shape &shape)
  {
    if (const auto *r = dynamic_cast< const usanov::Rectangle * >(&shape)) {
      return r->getCenter();
    }
    if (const auto *q = dynamic_cast< const usanov::Complexquad * >(&shape)) {
      return q->getCenter();
    }
    if (const auto *g = dynamic_cast< const usanov::Regular * >(&shape)) {
      return g->getCenter();
    }
    throw std::logic_error("centerOf: неизвестный тип фигуры");
  }

  void scaleAll(usanov::Shape *const shapes[], std::size_t count,
      usanov::point_t center, double k)
  {
    for (std::size_t i = 0; i < count; ++i) {
      const usanov::point_t c = centerOf(*shapes[i]);
      shapes[i]->scale(k);
      const usanov::point_t target{
          center.x + k * (c.x - center.x), center.y + k * (c.y - center.y)};
      shapes[i]->move(target);
    }
  }

  void printShapes(const char *title, const char *const names[],
      usanov::Shape *const shapes[], std::size_t count)
  {
    std::cout << "--- " << title << " ---\n";
    double total_area = 0.0;
    double min_x = 0.0, max_x = 0.0, min_y = 0.0, max_y = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      const usanov::rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;
      const double left = frame.pos.x - frame.width / HALF;
      const double right = frame.pos.x + frame.width / HALF;
      const double bottom = frame.pos.y - frame.height / HALF;
      const double top = frame.pos.y + frame.height / HALF;
      if (i == 0) {
        min_x = left;
        max_x = right;
        min_y = bottom;
        max_y = top;
      } else {
        min_x = std::min(min_x, left);
        max_x = std::max(max_x, right);
        min_y = std::min(min_y, bottom);
        max_y = std::max(max_y, top);
      }
      std::cout << names[i] << "\n";
      std::cout << "  area: " << area << "\n";
      std::cout << "  frame: (" << frame.pos.x << ", " << frame.pos.y << ") "
                << frame.width << " x " << frame.height << "\n";
    }
    std::cout << "total area: " << total_area << "\n";
    std::cout << "total frame: (" << (min_x + max_x) / HALF << ", "
              << (min_y + max_y) / HALF << ") " << max_x - min_x << " x "
              << max_y - min_y << "\n\n";
  }
}

int main()
{
  std::cout << std::fixed << std::setprecision(OUTPUT_PRECISION);
  try {
    usanov::Rectangle rect1(usanov::point_t{0.0, 0.0}, RECT_WIDTH, RECT_HEIGHT);
    usanov::Rectangle rect2(usanov::point_t{-RECT_COORD, -RECT_COORD},
        usanov::point_t{RECT2_TOP_RIGHT_X, RECT2_TOP_RIGHT_Y});
    usanov::Complexquad quad(usanov::point_t{0.0, 0.0},
        usanov::point_t{QUAD_COORD, QUAD_COORD},
        usanov::point_t{QUAD_COORD, 0.0}, usanov::point_t{0.0, QUAD_COORD});
    usanov::Regular polygon(usanov::point_t{POLYGON_CENTER, POLYGON_CENTER},
        POLYGON_VERTICES, POLYGON_RADIUS);

    usanov::Shape *shapes[] = {&rect1, &rect2, &quad, &polygon};
    const char *names[]
        = {"Rectangle 1", "Rectangle 2", "Complexquad", "Regular"};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    printShapes("Before", names, shapes, count);

    std::cout << "Введите координаты точки масштабирования x y: ";
    double px = 0.0, py = 0.0;
    if (!(std::cin >> px >> py) || !std::isfinite(px) || !std::isfinite(py)) {
      std::cerr
          << "Ошибка: координаты точки должны быть действительными числами\n";
      return EXIT_FAILURE;
    }

    std::cout << "Введите коэффициент масштабирования: ";
    double k = 0.0;
    if (!(std::cin >> k) || !std::isfinite(k) || k <= 0.0) {
      std::cerr << "Ошибка: коэффициент масштабирования должен быть "
                   "положительным числом\n";
      return EXIT_FAILURE;
    }

    scaleAll(shapes, count, usanov::point_t{px, py}, k);
    printShapes("After", names, shapes, count);
  } catch (const std::exception &e) {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return EXIT_FAILURE;
  }
  return 0;
}
