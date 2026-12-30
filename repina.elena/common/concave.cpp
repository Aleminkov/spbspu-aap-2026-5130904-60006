#include "concave.hpp"
#include <cmath>
#include <stdexcept>

namespace repina {
  static double cross(point_t a, point_t b, point_t c)
  {
    const point_t u{b.x - a.x, b.y - a.y};
    const point_t v{c.x - b.x, c.y - b.y};
    return u.x * v.y - u.y * v.x;
  }

  static void checkTurn(double turn, std::size_t& positive, std::size_t& negative)
  {
    if (turn > 0) {
      positive++;
    } else if (turn == 0) {
      throw std::invalid_argument("three consecutive points are collinear");
    } else {
      negative++;
    }
  }
}

repina::Concave::Concave(point_t cord1, point_t cord2, point_t cord3, point_t cord4):
  arr_{cord1, cord2, cord3, cord4}
{
  constexpr std::size_t majority_turns = vertex_count_ - 1;
  constexpr std::size_t minority_turns = 1;

  const double turn1 = cross(arr_[0], arr_[1], arr_[2]);
  const double turn2 = cross(arr_[1], arr_[2], arr_[3]);
  const double turn3 = cross(arr_[2], arr_[3], arr_[0]);
  const double turn4 = cross(arr_[3], arr_[0], arr_[1]);

  std::size_t positive = 0;
  std::size_t negative = 0;

  checkTurn(turn1, positive, negative);
  checkTurn(turn2, positive, negative);
  checkTurn(turn3, positive, negative);
  checkTurn(turn4, positive, negative);

  if (!((positive == majority_turns && negative == minority_turns)
      || (positive == minority_turns && negative == majority_turns))) {
    throw std::invalid_argument("not concave");
  }

  if ((positive == majority_turns && turn1 < 0) || (positive == minority_turns && turn1 > 0)) {
    center_index_ = 1;
  }
  if ((positive == majority_turns && turn2 < 0) || (positive == minority_turns && turn2 > 0)) {
    center_index_ = 2;
  }
  if ((positive == majority_turns && turn3 < 0) || (positive == minority_turns && turn3 > 0)) {
    center_index_ = 3;
  }
  if ((positive == majority_turns && turn4 < 0) || (positive == minority_turns && turn4 > 0)) {
    center_index_ = 0;
  }
}

double repina::Concave::getArea() const
{
  constexpr double area_divisor = 2.0;
  double sum = 0.0;

  for (std::size_t i = 0; i < vertex_count_; i++) {
    const std::size_t next = (i + 1) % vertex_count_;
    sum += arr_[i].x * arr_[next].y - arr_[i].y * arr_[next].x;
  }

  return std::abs(sum) / area_divisor;
}

repina::rectangle_t repina::Concave::getFrameRect() const
{
  constexpr double midpoint_divisor = 2.0;

  double min_x = arr_[0].x;
  double max_x = arr_[0].x;
  double min_y = arr_[0].y;
  double max_y = arr_[0].y;

  for (std::size_t i = 1; i < vertex_count_; i++) {
    if (arr_[i].x < min_x) {
      min_x = arr_[i].x;
    }
    if (arr_[i].x > max_x) {
      max_x = arr_[i].x;
    }
    if (arr_[i].y < min_y) {
      min_y = arr_[i].y;
    }
    if (arr_[i].y > max_y) {
      max_y = arr_[i].y;
    }
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t pos{
    (min_x + max_x) / midpoint_divisor,
    (min_y + max_y) / midpoint_divisor
  };

  return {width, height, pos};
}

void repina::Concave::move(double dx, double dy)
{
  for (std::size_t i = 0; i < vertex_count_; i++) {
    arr_[i].x += dx;
    arr_[i].y += dy;
  }
}

void repina::Concave::move(point_t end)
{
  const double dx = end.x - arr_[center_index_].x;
  const double dy = end.y - arr_[center_index_].y;
  move(dx, dy);
}

void repina::Concave::scale(double k)
{
  if (k <= 0) {
    throw std::invalid_argument("k must be positive");
  }

  const point_t cord_centre = arr_[center_index_];
  for (std::size_t i = 0; i < vertex_count_; i++) {
    arr_[i].x = cord_centre.x + (arr_[i].x - cord_centre.x) * k;
    arr_[i].y = cord_centre.y + (arr_[i].y - cord_centre.y) * k;
  }
}
