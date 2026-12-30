#include "circle.hpp"
#include <stdexcept>

namespace
{
  const double pi = 3.14159265358979323846;
  const double diameterMultiplier = 2.0;
}

aleshin::Circle::Circle(const point_t center, const double radius):
  center_(center),
  radius_(radius)
{
  if (radius <= 0.0)
  {
    throw std::invalid_argument("circle radius must be positive");
  }
}

aleshin::Shape *aleshin::Circle::clone() const
{
  return new Circle(*this);
}

double aleshin::Circle::getArea() const
{
  return pi * radius_ * radius_;
}

aleshin::rectangle_t aleshin::Circle::getFrameRect() const
{
  return rectangle_t{diameterMultiplier * radius_, diameterMultiplier * radius_, center_};
}

void aleshin::Circle::move(const point_t p)
{
  center_ = p;
}

void aleshin::Circle::move(const double dx, const double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void aleshin::Circle::scale(const double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }

  radius_ *= k;
}
