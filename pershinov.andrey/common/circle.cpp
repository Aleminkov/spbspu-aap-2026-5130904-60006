#include "./circle.hpp"

namespace pershinov {
  Circle::Circle(double radius, point_t pos):
    radius_(radius),
    pos_(pos)
  {}

  double Circle::getArea() const noexcept
  {
    const double pi = 3.14159265358979323846;
    return pi * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const noexcept
  {
    const double diameter = 2 * radius_;
    return {diameter, diameter, pos_};
  }

  void Circle::move(point_t a) noexcept
  {
    pos_ = a;
  }

  void Circle::move(double x, double y) noexcept
  {
    pos_.x += x;
    pos_.y += y;
  }

  void Circle::scale(double s) noexcept
  {
    radius_ *= s;
  }

  Shape *Circle::clone() const
  {
    return new Circle(*this);
  }
}
