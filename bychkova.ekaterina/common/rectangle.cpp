#include "rectangle.hpp"
#include <stdexcept>

namespace bychkova {
  Rectangle::Rectangle(point_t pos, float width, float height):
    rect_{pos, width, height}
  {
    if (!(width > 0.0f) || !(height > 0.0f)) {
      throw std::invalid_argument("Rectangle sides must be positive");
    }
  }

  float Rectangle::getArea() const noexcept
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const noexcept
  {
    return rect_;
  }

  void Rectangle::move(const point_t& pos) noexcept
  {
    rect_.pos = pos;
  }

  void Rectangle::move(float dx, float dy) noexcept
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(float coefficient)
  {
    if (!(coefficient > 0.0f)) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    rect_.width *= coefficient;
    rect_.height *= coefficient;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
