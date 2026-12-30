#include "shapes/rectangle.hpp"

chizhova::Rectangle::Rectangle(const point_t& center, double width, double height):
  frame_{width, height, center}
{
  detail::validatePoint(center);
  detail::validatePositive(width, "Rectangle width must be positive and finite.");
  detail::validatePositive(height, "Rectangle height must be positive and finite.");
}

double chizhova::Rectangle::getArea() const
{
  return detail::finiteResult(frame_.width * frame_.height);
}

chizhova::rectangle_t chizhova::Rectangle::getFrameRect() const
{
  return frame_;
}

void chizhova::Rectangle::move(const point_t& position)
{
  detail::validatePoint(position);
  frame_.pos = position;
}

void chizhova::Rectangle::move(double dx, double dy)
{
  move({frame_.pos.x + dx, frame_.pos.y + dy});
}

void chizhova::Rectangle::scale(double factor)
{
  detail::validatePositive(factor, "The scale factor must be positive and finite.");
  const double width = detail::scaledLength(frame_.width, factor);
  const double height = detail::scaledLength(frame_.height, factor);
  frame_ = {width, height, frame_.pos};
}
