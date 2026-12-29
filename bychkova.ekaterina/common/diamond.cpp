#include "diamond.hpp"
#include <stdexcept>

bychkova::Diamond::Diamond(point_t center, float horizontal_diagonal, float vertical_diagonal):
  rect_{center, horizontal_diagonal, vertical_diagonal}
{
  if (!(horizontal_diagonal > 0.0f) || !(vertical_diagonal > 0.0f)) {
    throw std::invalid_argument("Diamond diagonals must be positive");
  }
}

float bychkova::Diamond::getArea() const noexcept
{
  constexpr float half_divisor = 2.0f;
  return rect_.width * rect_.height / half_divisor;
}

bychkova::rectangle_t bychkova::Diamond::getFrameRect() const noexcept
{
  return rect_;
}

void bychkova::Diamond::move(const point_t &pos) noexcept
{
  rect_.pos = pos;
}

void bychkova::Diamond::move(float dx, float dy) noexcept
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void bychkova::Diamond::scale(float coefficient)
{
  if (!(coefficient > 0.0f)) {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  rect_.width *= coefficient;
  rect_.height *= coefficient;
}
