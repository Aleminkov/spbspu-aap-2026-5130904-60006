#include <iostream>
#include <cstddef>

#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/square.hpp"

namespace pershinov
{
  void print(Shape *const *shapes, std::size_t shapes_len);
  void scaleAll(Shape *const *shapes, std::size_t shapes_len, point_t pivot, double factor);
}

void pershinov::print(Shape *const *shapes, std::size_t shapes_len)
{
  const rectangle_t firstFrame = shapes[0]->getFrameRect();
  double left = firstFrame.pos.x - firstFrame.width / 2;
  double right = firstFrame.pos.x + firstFrame.width / 2;
  double bot = firstFrame.pos.y - firstFrame.height / 2;
  double top = firstFrame.pos.y + firstFrame.height / 2;
  double area_sum = 0;
  for (std::size_t i = 0; i < shapes_len; ++i)
  {
    const auto shape = shapes[i];
    std::cout << (shape->getArea()) << "\n";
    const rectangle_t frame = shape->getFrameRect();
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << "\n";
    const double currentLeft = frame.pos.x - frame.width / 2;
    if (currentLeft < left)
    {
      left = currentLeft;
    }
    const double currentRight = frame.pos.x + frame.width / 2;
    if (currentRight > right)
    {
      right = currentRight;
    }
    const double currentBot = frame.pos.y - frame.height / 2;
    if (currentBot < bot)
    {
      bot = currentBot;
    }
    const double currentTop = frame.pos.y + frame.height / 2;
    if (currentTop > top)
    {
      top = currentTop;
    }
    area_sum += shape->getArea();
  }
  std::cout << area_sum << "\n";
  const double widthFrame = right - left;
  const double heightFrame = top - bot;
  const point_t posFrame{(left + right) / 2, (bot + top) / 2};
  std::cout << widthFrame << ' ' << heightFrame << ' ' << posFrame.x << ' ' << posFrame.y << "\n";
}

void pershinov::scaleAll(Shape *const *shapes, std::size_t shapes_len, point_t pivot, double factor)
{
  for (std::size_t i = 0; i < shapes_len; ++i)
  {
    const auto shape = shapes[i];
    const point_t pos = shape->getFrameRect().pos;
    const double newX = pivot.x + (pos.x - pivot.x) * factor;
    const double newY = pivot.y + (pos.y - pivot.y) * factor;
    shape->scale(factor);
    const point_t currentPos = shape->getFrameRect().pos;
    const double dx = newX - currentPos.x;
    const double dy = newY - currentPos.y;
    shape->move(dx, dy);
  }
}

int main()
{
  const std::size_t shapes_len = 3;
  const double rect_width = 6.0;
  const double rect_height = 2.0;
  const pershinov::point_t center{5.0, 4.0};
  pershinov::Rectangle rect{rect_width, rect_height, center};
  pershinov::Circle circ{3, center};
  pershinov::Square sq{4, center};
  pershinov::Shape *const shapes[shapes_len] = {&rect, &circ, &sq};
  pershinov::print(shapes, shapes_len);
  double x = 0;
  double y = 0;
  double scale = 0;
  if (not(std::cin >> x >> y >> scale) || scale <= 0)
  {
    std::cerr << "Invalid scaling parameters\n";
    return 1;
  }
  const pershinov::point_t pivot{x, y};
  pershinov::scaleAll(shapes, shapes_len, pivot, scale);
  pershinov::print(shapes, shapes_len);
}

