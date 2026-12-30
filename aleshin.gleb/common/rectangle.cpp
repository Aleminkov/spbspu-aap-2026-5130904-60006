#include "rectangle.hpp"
#include <stdexcept>

aleshin::Rectangle::Rectangle(const point_t center, const double width, const double height):
  rect_{width, height, center}
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("rectangle sides must be positive");
  }
}

aleshin::Rectangle::Rectangle(const point_t left_bottom, const point_t right_top):
  rect_{0.0, 0.0, point_t{0.0, 0.0}}
{
  const double width = right_top.x - left_bottom.x;
  const double height = right_top.y - left_bottom.y;
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("invalid rectangle corners");
  }
  rect_ = rectangle_t{width, height, point_t{left_bottom.x + width / 2, left_bottom.y + height / 2}};
}

double aleshin::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

aleshin::rectangle_t aleshin::Rectangle::getFrameRect() const
{
  return rect_;
}

void aleshin::Rectangle::move(const point_t p)
{
  rect_.pos = p;
}

void aleshin::Rectangle::move(const double dx, const double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void aleshin::Rectangle::scale(const double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  rect_.width *= k;
  rect_.height *= k;
}
