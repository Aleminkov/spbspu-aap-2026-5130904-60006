#include "concave.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace zorin {
  namespace {
    const size_t count = 4;

    double cross(const point_t & a, const point_t & b, const point_t & c)
    {
      return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    }

    bool inside(const point_t & p, const point_t & a, const point_t & b, const point_t & c)
    {
      const double x = cross(a, b, p);
      const double y = cross(b, c, p);
      const double z = cross(c, a, p);
      return (x > 0 && y > 0 && z > 0) || (x < 0 && y < 0 && z < 0);
    }
  }
}

zorin::Concave::Concave(const point_t & a, const point_t & b, const point_t & c, const point_t & d):
  points_{a, b, c, d},
  center_(count)
{
  for (size_t i = 0; i < count; ++i) {
    if (!std::isfinite(points_[i].x) || !std::isfinite(points_[i].y)) {
      throw std::invalid_argument("Invalid concave");
    }
  }
  for (size_t i = 0; i < count; ++i) {
    if (inside(points_[i], points_[(i + 1) % count], points_[(i + 2) % count], points_[(i + 3) % count])) {
      center_ = i;
      break;
    }
  }
  if (center_ == count) {
    throw std::invalid_argument("Invalid concave");
  }
}

double zorin::Concave::getArea() const
{
  double sum = 0;
  for (size_t i = 1; i + 1 < count; ++i) {
    sum += cross(points_[0], points_[i], points_[i + 1]);
  }
  return std::abs(sum) / 2;
}

zorin::rectangle_t zorin::Concave::getFrameRect() const
{
  double left = points_[0].x;
  double right = left;
  double bottom = points_[0].y;
  double top = bottom;
  for (size_t i = 1; i < count; ++i) {
    left = std::min(left, points_[i].x);
    right = std::max(right, points_[i].x);
    bottom = std::min(bottom, points_[i].y);
    top = std::max(top, points_[i].y);
  }
  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void zorin::Concave::move(const point_t & p)
{
  move(p.x - points_[center_].x, p.y - points_[center_].y);
}

void zorin::Concave::move(double dx, double dy)
{
  for (size_t i = 0; i < count; ++i) {
    points_[i].x += dx;
    points_[i].y += dy;
  }
}

void zorin::Concave::scale(double k)
{
  if (!std::isfinite(k) || k <= 0) {
    throw std::invalid_argument("Invalid scale");
  }
  const point_t p = points_[center_];
  for (size_t i = 0; i < count; ++i) {
    points_[i].x = p.x + (points_[i].x - p.x) * k;
    points_[i].y = p.y + (points_[i].y - p.y) * k;
  }
}

zorin::Shape * zorin::Concave::clone() const
{
  return new Concave(*this);
}
