#include "ellipse.hpp"

namespace {
  constexpr double TWO = 2.0;
  constexpr double PI = 3.14159265358979323846;
}

namespace belova {
  Ellipse::Ellipse(double radius_x, double radius_y, const point_t &center):
    radius_x_(radius_x),
    radius_y_(radius_y),
    center_(center)
  {}

  point_t Ellipse::getCenter() const
  {
    return center_;
  }
  double Ellipse::getArea() const
  {
    return PI * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {TWO * radius_x_, TWO * radius_y_, center_};
  }

  void Ellipse::move(const point_t &point)
  {
    center_ = point;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double coefficient)
  {
    radius_x_ *= coefficient;
    radius_y_ *= coefficient;
  }
  Shape *Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
