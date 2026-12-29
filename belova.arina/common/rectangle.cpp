#include "rectangle.hpp"

namespace belova {
  Rectangle::Rectangle(double width, double height, const point_t &center):
    width_(width),
    height_(height),
    center_(center)
  {}
  point_t Rectangle::getCenter() const
  {
    return center_;
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t &point)
  {
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double coefficient)
  {
    width_ *= coefficient;
    height_ *= coefficient;
  }
  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
