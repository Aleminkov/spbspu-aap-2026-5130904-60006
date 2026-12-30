#include "polygon.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>

namespace {
  float doubledSignedArea(const bychkova::point_t *vertices, std::size_t count) noexcept
  {
    float sum = 0.0f;
    for (std::size_t i = 0; i < count; ++i) {
      const bychkova::point_t &a = vertices[i];
      const bychkova::point_t &b = vertices[(i + 1) % count];
      sum += a.x * b.y - b.x * a.y;
    }
    return sum;
  }

  bychkova::point_t computeCentroid(const bychkova::point_t *vertices, std::size_t count) noexcept
  {
    constexpr float area_epsilon = 1e-6f;
    constexpr float centroid_divisor = 3.0f;

    const float area2 = doubledSignedArea(vertices, count);
    bychkova::point_t center{0.0f, 0.0f};

    if (std::fabs(area2) < area_epsilon) {
      for (std::size_t i = 0; i < count; ++i) {
        center.x += vertices[i].x;
        center.y += vertices[i].y;
      }
      const float n = static_cast< float >(count);
      center.x /= n;
      center.y /= n;
      return center;
    }

    float cx = 0.0f;
    float cy = 0.0f;
    for (std::size_t i = 0; i < count; ++i) {
      const bychkova::point_t &a = vertices[i];
      const bychkova::point_t &b = vertices[(i + 1) % count];
      const float cross = a.x * b.y - b.x * a.y;
      cx += (a.x + b.x) * cross;
      cy += (a.y + b.y) * cross;
    }
    center.x = cx / (centroid_divisor * area2);
    center.y = cy / (centroid_divisor * area2);
    return center;
  }
}

bychkova::Polygon::Polygon(const Polygon &other):
  vertices_(new point_t[other.count_]),
  count_(other.count_),
  center_(other.center_)
{
  for (std::size_t i = 0; i < count_; ++i) {
    vertices_[i] = other.vertices_[i];
  }
}

bychkova::Polygon::Polygon(const point_t *vertices, std::size_t count):
  vertices_(nullptr),
  count_(count),
  center_{0.0f, 0.0f}
{
  constexpr std::size_t min_vertices = 3;
  if (vertices == nullptr || count < min_vertices) {
    throw std::invalid_argument("Polygon requires at least three vertices");
  }
  vertices_ = new point_t[count_];
  for (std::size_t i = 0; i < count_; ++i) {
    vertices_[i] = vertices[i];
  }
  center_ = computeCentroid(vertices_, count_);
}

bychkova::Polygon::~Polygon()
{
  delete[] vertices_;
}

bychkova::Polygon &bychkova::Polygon::operator=(Polygon other)
{
  swap(other);
  return *this;
}

void bychkova::Polygon::swap(Polygon &other) noexcept
{
  std::swap(vertices_, other.vertices_);
  std::swap(count_, other.count_);
  std::swap(center_, other.center_);
}

float bychkova::Polygon::getArea() const noexcept
{
  constexpr float half_divisor = 2.0f;
  return std::fabs(doubledSignedArea(vertices_, count_)) / half_divisor;
}

bychkova::rectangle_t bychkova::Polygon::getFrameRect() const noexcept
{
  constexpr float half_divisor = 2.0f;
  float min_x = vertices_[0].x;
  float max_x = vertices_[0].x;
  float min_y = vertices_[0].y;
  float max_y = vertices_[0].y;

  for (std::size_t i = 1; i < count_; ++i) {
    if (vertices_[i].x < min_x) {
      min_x = vertices_[i].x;
    }
    if (vertices_[i].x > max_x) {
      max_x = vertices_[i].x;
    }
    if (vertices_[i].y < min_y) {
      min_y = vertices_[i].y;
    }
    if (vertices_[i].y > max_y) {
      max_y = vertices_[i].y;
    }
  }
  return rectangle_t{{(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor}, max_x - min_x, max_y - min_y};
}

void bychkova::Polygon::move(const point_t &pos) noexcept
{
  move(pos.x - center_.x, pos.y - center_.y);
}

void bychkova::Polygon::move(float dx, float dy) noexcept
{
  for (std::size_t i = 0; i < count_; ++i) {
    vertices_[i].x += dx;
    vertices_[i].y += dy;
  }
  center_.x += dx;
  center_.y += dy;
}

void bychkova::Polygon::scale(float coefficient)
{
  if (!(coefficient > 0.0f)) {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  for (std::size_t i = 0; i < count_; ++i) {
    vertices_[i].x = center_.x + (vertices_[i].x - center_.x) * coefficient;
    vertices_[i].y = center_.y + (vertices_[i].y - center_.y) * coefficient;
  }
}
