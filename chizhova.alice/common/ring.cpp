#include "shapes/ring.hpp"
#include <stdexcept>

chizhova::Ring::Ring(const point_t& center, double outer_radius, double inner_radius):
  center_(center),
  outer_radius_(outer_radius),
  inner_radius_(inner_radius)
{
  detail::validatePoint(center);
  detail::validatePositive(outer_radius, "Outer radius must be positive and finite.");
  detail::validatePositive(inner_radius, "Inner radius must be positive and finite.");
  if (inner_radius >= outer_radius)
  {
    throw std::invalid_argument("The inner radius must be smaller than the outer radius.");
  }
}

double chizhova::Ring::getArea() const
{
  const double thickness = outer_radius_ - inner_radius_;
  const double weighted_thickness = thickness * (detail::pi * (1.0 + inner_radius_ / outer_radius_));
  return detail::finiteResult(weighted_thickness * outer_radius_);
}

chizhova::rectangle_t chizhova::Ring::getFrameRect() const
{
  const double diameter = detail::finiteResult(2.0 * outer_radius_);
  return {diameter, diameter, center_};
}

void chizhova::Ring::move(const point_t& position)
{
  detail::validatePoint(position);
  center_ = position;
}

void chizhova::Ring::move(double dx, double dy)
{
  move({center_.x + dx, center_.y + dy});
}

void chizhova::Ring::scale(double factor)
{
  detail::validatePositive(factor, "The scale factor must be positive and finite.");
  const double outer_radius = detail::scaledLength(outer_radius_, factor);
  const double inner_radius = detail::scaledLength(inner_radius_, factor);
  if (outer_radius <= inner_radius)
  {
    throw std::underflow_error("The scaled radii round to the same value.");
  }
  outer_radius_ = outer_radius;
  inner_radius_ = inner_radius;
}
