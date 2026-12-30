#include "shapes/regular.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

chizhova::Regular::Regular(const point_t& center, double vertex_count, double radius):
  center_(center),
  vertex_count_(vertex_count),
  radius_(radius)
{
  detail::validatePoint(center);
  detail::validatePositive(radius, "Polygon radius must be positive and finite.");
  constexpr double min_vertices = 3.0;
  if (!std::isfinite(vertex_count) || vertex_count < min_vertices || std::floor(vertex_count) != vertex_count)
  {
    throw std::invalid_argument("The polygon needs a whole number of vertices, at least three.");
  }
}

double chizhova::Regular::getArea() const
{
  const double step = 2.0 * detail::pi / vertex_count_;
  const double unit_area = (vertex_count_ / 2.0) * std::sin(step);
  return detail::finiteResult((unit_area * radius_) * radius_);
}

chizhova::rectangle_t chizhova::Regular::getFrameRect() const
{
  const double half_step = detail::pi / vertex_count_;
  const double remainder = std::fmod(vertex_count_, 4.0);
  const double gap_to_top = std::min(remainder, 4.0 - remainder) * (half_step / 2.0);
  const double top = radius_ * std::cos(gap_to_top);

  const double half_gap_sine = std::sin(half_step / 2.0);
  const double x_shift_ratio = std::fmod(vertex_count_, 2.0) * half_gap_sine * half_gap_sine;
  const double center_x = detail::finiteResult(center_.x + radius_ * x_shift_ratio);
  const double width = detail::finiteResult(radius_ * (2.0 * (1.0 - x_shift_ratio)));
  const double height = detail::finiteResult(2.0 * top);
  return {width, height, {center_x, center_.y}};
}

void chizhova::Regular::move(const point_t& position)
{
  detail::validatePoint(position);
  center_ = position;
}

void chizhova::Regular::move(double dx, double dy)
{
  move({center_.x + dx, center_.y + dy});
}

void chizhova::Regular::scale(double factor)
{
  detail::validatePositive(factor, "The scale factor must be positive and finite.");
  radius_ = detail::scaledLength(radius_, factor);
}
