#include "rubber.hpp"
#include <stdexcept>
#include <cmath>

namespace braterskaia
{
  namespace
  {
    const double PI = 3.14159265358979323846;
    const double TWO = 2.0;
  }

  Rubber::Rubber(const point_t& center, double outer_radius, double inner_radius, const point_t& inner_offset):
    pos_(center),
    outer_radius_(outer_radius),
    inner_radius_(inner_radius),
    inner_offset_(inner_offset)
  {
    if (outer_radius_ <= 0.0 || inner_radius_ <= 0.0)
    {
      throw std::invalid_argument("Error: radii must be positive");
    }
    const double dist = std::sqrt(inner_offset_.x * inner_offset_.x + inner_offset_.y * inner_offset_.y);
    if (dist + inner_radius_ >= outer_radius_)
    {
      throw std::invalid_argument("Error: inner circle is not strictly inside the outer one");
    }
  }

  Shape* Rubber::clone() const
  {
    return new Rubber(*this);
  }

  double Rubber::getArea() const
  {
    return PI * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Rubber::getFrameRect() const
  {
    const point_t outer_center = {pos_.x - inner_offset_.x, pos_.y - inner_offset_.y};
    return {outer_center, outer_radius_ * TWO, outer_radius_ * TWO};
  }

  void Rubber::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Rubber::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rubber::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Error: scale coefficient must be positive");
    }
    outer_radius_ *= k;
    inner_radius_ *= k;
    inner_offset_.x *= k;
    inner_offset_.y *= k;
  }
}
