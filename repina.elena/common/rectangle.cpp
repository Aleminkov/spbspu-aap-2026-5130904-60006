#include "rectangle.hpp"
#include <stdexcept>

repina::Rectangle::Rectangle(double width, double height, point_t pos):
  rect_{width, height, pos}
{
    if (rect_.width <= 0 || rect_.height <= 0) {
        throw std::invalid_argument("width and height must be positive");
    }
}

double repina::Rectangle::getArea() const
{
    return rect_.width * rect_.height;
}

repina::rectangle_t repina::Rectangle::getFrameRect() const
{
    return rect_;
}

void repina::Rectangle::move(point_t end)
{
    rect_.pos.x = end.x;
    rect_.pos.y = end.y;
}

void repina::Rectangle::move(double dx, double dy)
{
    rect_.pos.x += dx;
    rect_.pos.y += dy;
}

void repina::Rectangle::scale(double k)
{
    if (k <= 0) {
        throw std::invalid_argument("k must be positive");
    }
    rect_.width *= k;
    rect_.height *= k;
}
