#include "concave.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace {
  constexpr double TWO = 2.0;
}
namespace belova {
  Concave::Concave(const point_t &concave_point, const point_t &point2, const point_t &point3, const point_t &point4):
    points_{concave_point, point2, point3, point4}
  {}
  point_t Concave::getCenter() const
  {
    return points_[0];
  }
  double Concave::getArea() const
  {
    double sum = 0.0;

    for (int i = 0; i < 4; ++i) {
      const int next = (i + 1) % 4;
      sum += points_[i].x * points_[next].y - points_[next].x * points_[i].y;
    }

    return std::abs(sum) / TWO;
  }

  rectangle_t Concave::getFrameRect() const
  {
    double min_x = points_[0].x;
    double max_x = points_[0].x;
    double min_y = points_[0].y;
    double max_y = points_[0].y;

    for (int i = 1; i < 4; ++i) {
      min_x = std::min(min_x, points_[i].x);
      max_x = std::max(max_x, points_[i].x);
      min_y = std::min(min_y, points_[i].y);
      max_y = std::max(max_y, points_[i].y);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / TWO, (min_y + max_y) / TWO}};
  }

  void Concave::move(const point_t &point)
  {
    const double dx = point.x - points_[0].x;
    const double dy = point.y - points_[0].y;
    move(dx, dy);
  }

  void Concave::move(double dx, double dy)
  {
    for (int i = 0; i < 4; ++i) {
      points_[i].x += dx;
      points_[i].y += dy;
    }
  }

  void Concave::scale(double coefficient)
  {
    if (coefficient <= 0.0) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    const point_t center = points_[0];

    for (int i = 1; i < 4; ++i) {
      points_[i].x = center.x + (points_[i].x - center.x) * coefficient;
      points_[i].y = center.y + (points_[i].y - center.y) * coefficient;
    }
  }
  Shape *Concave::clone() const
  {
    return new Concave(*this);
  }
}
