#include "polygon.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>

namespace {
  constexpr float AREA_EPSILON = 1e-6f;
  constexpr float CENTROID_DIVISOR = 3.0f;
  constexpr float HALF_DIVISOR = 2.0f;
  constexpr std::size_t MIN_VERTICES = 3;

  float doubledSignedArea(const bychkova::point_t* vertices, std::size_t count) noexcept
  {
    float sum = 0.0f;
    for (std::size_t i = 0; i < count; ++i) {
      const bychkova::point_t& a = vertices[i];
      const bychkova::point_t& b = vertices[(i + 1) % count];
      sum += a.x * b.y - b.x * a.y;
    }
    return sum;
  }

  bychkova::point_t computeCentroid(const bychkova::point_t* vertices, std::size_t count) noexcept
  {
    const float area2 = doubledSignedArea(vertices, count);
    bychkova::point_t center{0.0f, 0.0f};

    if (std::fabs(area2) < AREA_EPSILON) {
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
      const bychkova::point_t& a = vertices[i];
      const bychkova::point_t& b = vertices[(i + 1) % count];
      const float cross = a.x * b.y - b.x * a.y;
      cx += (a.x + b.x) * cross;
      cy += (a.y + b.y) * cross;
    }
    center.x = cx / (CENTROID_DIVISOR * area2);
    center.y = cy / (CENTROID_DIVISOR * area2);
    return center;
  }
}

namespace bychkova {
  Polygon::Polygon(const point_t* vertices, std::size_t count):
    vertices_(nullptr),
    count_(count),
    center_{0.0f, 0.0f}
  {
    if (vertices == nullptr || count < MIN_VERTICES) {
      throw std::invalid_argument("Polygon requires at least three vertices");
    }
    vertices_ = new point_t[count_];
    for (std::size_t i = 0; i < count_; ++i) {
      vertices_[i] = vertices[i];
    }
    center_ = computeCentroid(vertices_, count_);
  }

  Polygon::Polygon(const Polygon& other):
    vertices_(new point_t[other.count_]),
    count_(other.count_),
    center_(other.center_)
  {
    for (std::size_t i = 0; i < count_; ++i) {
      vertices_[i] = other.vertices_[i];
    }
  }

  Polygon& Polygon::operator=(Polygon other)
  {
    swap(other);
    return *this;
  }

  Polygon::~Polygon()
  {
    delete[] vertices_;
  }

  void Polygon::swap(Polygon& other) noexcept
  {
    std::swap(vertices_, other.vertices_);
    std::swap(count_, other.count_);
    std::swap(center_, other.center_);
  }

  float Polygon::getArea() const noexcept
  {
    return std::fabs(doubledSignedArea(vertices_, count_)) / HALF_DIVISOR;
  }

  rectangle_t Polygon::getFrameRect() const noexcept
  {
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

    return rectangle_t{{(min_x + max_x) / HALF_DIVISOR, (min_y + max_y) / HALF_DIVISOR}, max_x - min_x, max_y - min_y};
  }

  void Polygon::move(const point_t& pos) noexcept
  {
    move(pos.x - center_.x, pos.y - center_.y);
  }

  void Polygon::move(float dx, float dy) noexcept
  {
    for (std::size_t i = 0; i < count_; ++i) {
      vertices_[i].x += dx;
      vertices_[i].y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Polygon::scale(float coefficient)
  {
    if (!(coefficient > 0.0f)) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    for (std::size_t i = 0; i < count_; ++i) {
      vertices_[i].x = center_.x + (vertices_[i].x - center_.x) * coefficient;
      vertices_[i].y = center_.y + (vertices_[i].y - center_.y) * coefficient;
    }
  }

  Shape* Polygon::clone() const
  {
    return new Polygon(*this);
  }
}
