#include "./square.hpp"

namespace pershinov {
  Square::Square(double side, point_t pos):
    rectangle_t{side, side, pos}
  {}

  double Square::getArea() const noexcept
  {
    return width * height;
  }

  rectangle_t Square::getFrameRect() const noexcept
  {
    return {width, height, pos};
  }

  void Square::move(point_t a) noexcept
  {
    pos = a;
  }

  void Square::move(double x, double y) noexcept
  {
    pos.x += x;
    pos.y += y;
  }

  void Square::scale(double s) noexcept
  {
    width *= s;
    height *= s;
  }
  Shape *Square::clone() const
  {
    return new Square(*this);
  }
}
