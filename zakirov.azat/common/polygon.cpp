#include "shapes/polygon.hpp"
#include <cmath>
#include <stdexcept>

zakirov::Polygon::Polygon(const Polygon& other):
  offsets_(new point_t[other.size_]),
  size_(other.size_),
  center_(other.center_),
  area_(other.area_)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    offsets_[i] = other.offsets_[i];
  }
}

zakirov::Polygon::Polygon(const point_t* points, std::size_t size):
  offsets_(nullptr),
  size_(size),
  center_{0.0, 0.0},
  area_(0.0)
{
  const std::size_t min_vertices = 3;
  if ((points == nullptr) || (size < min_vertices))
  {
    throw std::invalid_argument("У многоугольника должно быть хотя бы три вершины");
  }
  for (std::size_t i = 0; i < size; ++i)
  {
    if (!std::isfinite(points[i].x) || !std::isfinite(points[i].y))
    {
      throw std::invalid_argument("Неверные координаты вершины многоугольника");
    }
  }

  double double_area = 0.0;
  for (std::size_t i = 1; (i + 1) < size; ++i)
  {
    const double x1 = points[i].x - points[0].x;
    const double y1 = points[i].y - points[0].y;
    const double x2 = points[i + 1].x - points[0].x;
    const double y2 = points[i + 1].y - points[0].y;
    const double cross = x1 * y2 - x2 * y1;
    double_area += cross;
    center_.x += (x1 + x2) * cross;
    center_.y += (y1 + y2) * cross;
  }
  if (!std::isfinite(double_area) || (double_area == 0.0))
  {
    throw std::invalid_argument("Неверная площадь многоугольника");
  }

  const double half = 0.5;
  const double centroid_factor = 3.0;
  area_ = std::abs(double_area) * half;
  center_.x = points[0].x + center_.x / double_area / centroid_factor;
  center_.y = points[0].y + center_.y / double_area / centroid_factor;
  if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
  {
    throw std::invalid_argument("Неверный центр многоугольника");
  }
  offsets_ = new point_t[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    offsets_[i] = {points[i].x - center_.x, points[i].y - center_.y};
  }
}

zakirov::Polygon::~Polygon()
{
  delete[] offsets_;
}

zakirov::Shape* zakirov::Polygon::clone() const
{
  return new Polygon(*this);
}

double zakirov::Polygon::getArea() const
{
  return area_;
}

zakirov::rectangle_t zakirov::Polygon::getFrameRect() const
{
  const double half = 0.5;
  point_t lower = offsets_[0];
  point_t upper = offsets_[0];
  for (std::size_t i = 1; i < size_; ++i)
  {
    lower.x = std::fmin(lower.x, offsets_[i].x);
    lower.y = std::fmin(lower.y, offsets_[i].y);
    upper.x = std::fmax(upper.x, offsets_[i].x);
    upper.y = std::fmax(upper.y, offsets_[i].y);
  }
  const double width = upper.x - lower.x;
  const double height = upper.y - lower.y;
  const double x = center_.x + (lower.x + width * half);
  const double y = center_.y + (lower.y + height * half);
  return {width, height, {x, y}};
}

void zakirov::Polygon::move(point_t pos)
{
  center_ = pos;
}

void zakirov::Polygon::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void zakirov::Polygon::scale(double coefficient)
{
  if (!std::isfinite(coefficient) || (coefficient <= 0.0))
  {
    throw std::invalid_argument("Коэффициент должен быть положительным");
  }
  for (std::size_t i = 0; i < size_; ++i)
  {
    offsets_[i].x *= coefficient;
    offsets_[i].y *= coefficient;
  }
  area_ = area_ * coefficient * coefficient;
}
