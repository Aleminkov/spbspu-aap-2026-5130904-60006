#include "./rectangle.hpp"

namespace pershinov {
  Rectangle::Rectangle(double width, double height, point_t pos):
    rectangle_t{width, height, pos}
  {}

  double Rectangle::getArea() const noexcept
  {
    return width * height;
  }

  rectangle_t Rectangle::getFrameRect() const noexcept
  {
    return {width, height, pos};
  }

  void Rectangle::move(point_t a) noexcept
  {
    pos = a;
  }

  void Rectangle::move(double x, double y) noexcept
  {
    pos.x += x;
    pos.y += y;
  }

  void Rectangle::scale(double s) noexcept
  {
    width *= s;
    height *= s;
  }
  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
