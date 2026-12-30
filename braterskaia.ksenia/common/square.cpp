#include "square.hpp"
#include <stdexcept>

namespace braterskaia
{
  Square::Square(const point_t& pos, double side):
    pos_(pos),
    side_(side)
  {
    if (side_ <= 0.0)
    {
      throw std::invalid_argument("Error: invalid side");
    }
  }

  Square::Square(double side):
    Square({0.0, 0.0}, side)
  {}

  Shape* Square::clone() const
  {
    return new Square(*this);
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return {pos_, side_, side_};
  }

  void Square::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Square::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Square::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Error: scale coefficient must be positive");
    }
    side_ *= k;
  }
}
