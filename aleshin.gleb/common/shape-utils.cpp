#include "shape-utils.hpp"
#include <stdexcept>

double aleshin::getTotalArea(const Shape * const * const shapes, const size_t n)
{
  double sum = 0.0;
  for (size_t i = 0; i < n; ++i)
  {
    sum += shapes[i]->getArea();
  }
  return sum;
}

aleshin::rectangle_t aleshin::getTotalFrameRect(const Shape * const * const shapes, const size_t n)
{
  if (n == 0)
  {
    return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
  }
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / 2;
  double max_x = first.pos.x + first.width / 2;
  double min_y = first.pos.y - first.height / 2;
  double max_y = first.pos.y + first.height / 2;
  for (size_t i = 1; i < n; ++i)
  {
    const rectangle_t f = shapes[i]->getFrameRect();
    const double l = f.pos.x - f.width / 2;
    const double r = f.pos.x + f.width / 2;
    const double b = f.pos.y - f.height / 2;
    const double t = f.pos.y + f.height / 2;
    min_x = l < min_x ? l : min_x;
    max_x = r > max_x ? r : max_x;
    min_y = b < min_y ? b : min_y;
    max_y = t > max_y ? t : max_y;
  }
  return rectangle_t{max_x - min_x, max_y - min_y, point_t{(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void aleshin::scaleAbout(Shape & shape, const point_t p, const double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  const point_t c = shape.getFrameRect().pos;
  shape.move(p);
  shape.scale(k);
  shape.move((c.x - p.x) * k, (c.y - p.y) * k);
}

void aleshin::scaleAll(Shape * const * const shapes, const size_t n, const point_t p, const double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  for (size_t i = 0; i < n; ++i)
  {
    scaleAbout(*shapes[i], p, k);
  }
}
