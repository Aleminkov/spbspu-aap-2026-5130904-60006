#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

zorin::Rectangle::Rectangle(const point_t & p, double w, double h):
  pos_(p),
  width_(w),
  height_(h)
{
  if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(w) || !std::isfinite(h) || w <= 0 || h <= 0) {
    throw std::invalid_argument("Invalid rectangle");
  }
}

double zorin::Rectangle::getArea() const
{
  return width_ * height_;
}

zorin::rectangle_t zorin::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void zorin::Rectangle::move(const point_t & p)
{
  pos_ = p;
}

void zorin::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void zorin::Rectangle::scale(double k)
{
  if (!std::isfinite(k) || k <= 0) {
    throw std::invalid_argument("Invalid scale");
  }
  width_ *= k;
  height_ *= k;
}

zorin::Shape * zorin::Rectangle::clone() const
{
  return new Rectangle(*this);
}
