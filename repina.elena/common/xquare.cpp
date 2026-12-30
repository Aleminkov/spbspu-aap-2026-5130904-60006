#include "xquare.hpp"
#include <cmath>
#include <stdexcept>

repina::Xquare::Xquare(double length, point_t pos):
  length_{length},
  pos_{pos}
{
    if (length_ <= 0) {
        throw std::invalid_argument("length must be positive");
    }
}

double repina::Xquare::getArea() const
{
    return length_ * length_;
}

repina::rectangle_t repina::Xquare::getFrameRect() const
{
    constexpr double diagonal_factor = 2.0;
    const double diagonal = std::sqrt(length_ * length_ * diagonal_factor);
    return {diagonal, diagonal, pos_};
}

void repina::Xquare::move(point_t end)
{
    pos_.x = end.x;
    pos_.y = end.y;
}

void repina::Xquare::move(double dx, double dy)
{
    pos_.x += dx;
    pos_.y += dy;
}

void repina::Xquare::scale(double k)
{
    if (k <= 0) {
        throw std::invalid_argument("k must be positive");
    }
    length_ *= k;
}
