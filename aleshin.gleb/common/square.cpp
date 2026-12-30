#include "square.hpp"
#include <stdexcept>

aleshin::Square::Square(const point_t center, const double side):
  center_(center),
  side_(side)
{
  if (side <= 0.0)
  {
    throw std::invalid_argument("square side must be positive");
  }
}

aleshin::Shape * aleshin::Square::clone() const
{
  return new Square(*this);
}

double aleshin::Square::getArea() const
{
  return side_ * side_;
}

aleshin::rectangle_t aleshin::Square::getFrameRect() const
{
  return rectangle_t{side_, side_, center_};
}

void aleshin::Square::move(const point_t p)
{
  center_ = p;
}

void aleshin::Square::move(const double dx, const double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void aleshin::Square::scale(const double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  side_ *= k;
}
