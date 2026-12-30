#include <cstddef>
#include <iostream>

#include "../common/circle.hpp"
#include "../common/composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"

namespace pershinov {
  void print(const CompositeShape &group);
  void scaleAll(CompositeShape &group, point_t pivot, double factor);
}

void pershinov::print(const pershinov::CompositeShape &group)
{
  const rectangle_t firstFrame = group.get(0).getFrameRect();
  double left = firstFrame.pos.x - firstFrame.width / 2;
  double right = firstFrame.pos.x + firstFrame.width / 2;
  double bot = firstFrame.pos.y - firstFrame.height / 2;
  double top = firstFrame.pos.y + firstFrame.height / 2;
  double area_sum = 0;
  for (std::size_t i = 0; i < group.size(); ++i) {
    const auto &shape = group.get(i);
    std::cout << (shape.getArea()) << "\n";
    const rectangle_t frame = shape.getFrameRect();
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << "\n";
    const double currentLeft = frame.pos.x - frame.width / 2;
    if (currentLeft < left) {
      left = currentLeft;
    }
    const double currentRight = frame.pos.x + frame.width / 2;
    if (currentRight > right) {
      right = currentRight;
    }
    const double currentBot = frame.pos.y - frame.height / 2;
    if (currentBot < bot) {
      bot = currentBot;
    }
    const double currentTop = frame.pos.y + frame.height / 2;
    if (currentTop > top) {
      top = currentTop;
    }
    area_sum += shape.getArea();
  }
  std::cout << area_sum << "\n";
  const double widthFrame = right - left;
  const double heightFrame = top - bot;
  const point_t posFrame{(left + right) / 2, (bot + top) / 2};
  std::cout << widthFrame << ' ' << heightFrame << ' ' << posFrame.x << ' ' << posFrame.y << "\n";
}
void pershinov::scaleAll(CompositeShape &group, point_t pivot, double factor)
{
  for (std::size_t i = 0; i < group.size(); ++i) {
    auto &shape = group.get(i);
    const point_t pos = shape.getFrameRect().pos;
    const double newX = pivot.x + (pos.x - pivot.x) * factor;
    const double newY = pivot.y + (pos.y - pivot.y) * factor;
    shape.scale(factor);
    const point_t currentPos = shape.getFrameRect().pos;
    const double dx = newX - currentPos.x;
    const double dy = newY - currentPos.y;
    shape.move(dx, dy);
  }
}

int main()
{
  const double rect_width = 6.0;
  const double rect_height = 2.0;
  pershinov::CompositeShape group;
  const pershinov::point_t center{5.0, 4.0};
  const pershinov::Rectangle rect{rect_width, rect_height, center};
  group.append(rect);
  const pershinov::Circle circ{3, center};
  group.append(circ);
  const pershinov::Square sq{4, center};
  group.append(sq);
  pershinov::print(group);
  double x = 0;
  double y = 0;
  double factor = 0;
  if (not(std::cin >> x >> y >> factor) || factor <= 0) {
    std::cerr << "Invalid scaling parameters\n";
    return 1;
  }
  const pershinov::point_t pivot{x, y};
  pershinov::scaleAll(group, pivot, factor);
  pershinov::print(group);
}
