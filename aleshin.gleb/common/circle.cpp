#include "circle.hpp"
#include <stdexcept>

const double PI = 3.14159265358979323846;

aleshin::Circle::Circle(const point_t center, const double radius):
  center_(center),
  radius_(radius)
{
  if (radius <= 0.0)
  {
    throw std::invalid_argument("circle radius must be positive");
  }
}

double aleshin::Circle::getArea() const
{
  return PI * radius_ * radius_;
}

aleshin::rectangle_t aleshin::Circle::getFrameRect() const
{
  return rectangle_t{2 * radius_, 2 * radius_, center_};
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
