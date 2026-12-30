#include "rubber.hpp"
#include <cmath>
#include <stdexcept>

zorin::Rubber::Rubber(const point_t & outer, double r, const point_t & inner, double s):
  outer_(outer),
  inner_(inner),
  r_(r),
  s_(s)
{
  const double dist = std::hypot(outer.x - inner.x, outer.y - inner.y);
  if (!std::isfinite(dist) || !std::isfinite(r) || !std::isfinite(s) || s <= 0 || dist <= 0 || dist >= r - s) {
    throw std::invalid_argument("Invalid rubber");
  }
}

double zorin::Rubber::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * (r_ * r_ - s_ * s_);
}

zorin::rectangle_t zorin::Rubber::getFrameRect() const
{
  return {2 * r_, 2 * r_, outer_};
}

void zorin::Rubber::move(const point_t & p)
{
  move(p.x - inner_.x, p.y - inner_.y);
}

void zorin::Rubber::move(double dx, double dy)
{
  inner_.x += dx;
  inner_.y += dy;
  outer_.x += dx;
  outer_.y += dy;
}

void zorin::Rubber::scale(double k)
{
  if (!std::isfinite(k) || k <= 0) {
    throw std::invalid_argument("Invalid scale");
  }
  outer_.x = inner_.x + (outer_.x - inner_.x) * k;
  outer_.y = inner_.y + (outer_.y - inner_.y) * k;
  r_ *= k;
  s_ *= k;
}

zorin::Shape * zorin::Rubber::clone() const
{
  return new Rubber(*this);
}
