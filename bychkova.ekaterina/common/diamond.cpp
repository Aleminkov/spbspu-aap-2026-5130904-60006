#include "diamond.hpp"
#include <stdexcept>

namespace {
  constexpr float HALF_DIVISOR = 2.0f;
}

namespace bychkova {
  Diamond::Diamond(point_t center, float horizontal_diagonal, float vertical_diagonal):
    rect_{center, horizontal_diagonal, vertical_diagonal}
  {
    if (!(horizontal_diagonal > 0.0f) || !(vertical_diagonal > 0.0f)) {
      throw std::invalid_argument("Diamond diagonals must be positive");
    }
  }

  float Diamond::getArea() const noexcept
  {
    return rect_.width * rect_.height / HALF_DIVISOR;
  }

  rectangle_t Diamond::getFrameRect() const noexcept
  {
    return rect_;
  }

  void Diamond::move(const point_t& pos) noexcept
  {
    rect_.pos = pos;
  }

  void Diamond::move(float dx, float dy) noexcept
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Diamond::scale(float coefficient)
  {
    if (!(coefficient > 0.0f)) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    rect_.width *= coefficient;
    rect_.height *= coefficient;
  }

  Shape* Diamond::clone() const
  {
    return new Diamond(*this);
  }
}
