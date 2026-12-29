#include "composite-shape.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>
namespace {
  constexpr double HALF = 2.0;
}
namespace belova {
  Composite::Composite(const Composite &other)
  {
    shapes_.reserve(other.shapes_.size());

    for (const auto &shape : other.shapes_) {
      shapes_.emplace_back(shape->clone());
    }
  }

  Composite &Composite::operator=(const Composite &other)
  {
    if (this != &other) {
      Composite copy(other);
      shapes_.swap(copy.shapes_);
    }
    return *this;
  }

  Shape *Composite::clone() const
  {
    return new Composite(*this);
  }

  double Composite::getArea() const
  {
    double area = 0.0;

    for (const auto &shape : shapes_) {
      area += shape->getArea();
    }

    return area;
  }

  rectangle_t Composite::getFrameRect() const
  {
    if (empty()) {
      throw std::logic_error("Empty composite has no frame rectangle");
    }

    const rectangle_t firstRect = shapes_.front()->getFrameRect();

    double left = firstRect.pos.x - firstRect.width / HALF;
    double right = firstRect.pos.x + firstRect.width / HALF;
    double bottom = firstRect.pos.y - firstRect.height / HALF;
    double top = firstRect.pos.y + firstRect.height / HALF;

    for (std::size_t i = 1; i < shapes_.size(); ++i) {
      const rectangle_t rect = shapes_[i]->getFrameRect();

      left = std::min(left, rect.pos.x - rect.width / HALF);
      right = std::max(right, rect.pos.x + rect.width / HALF);
      bottom = std::min(bottom, rect.pos.y - rect.height / HALF);
      top = std::max(top, rect.pos.y + rect.height / HALF);
    }

    return {right - left, top - bottom, {(left + right) / HALF, (bottom + top) / HALF}};
  }

  void Composite::move(const point_t &point)
  {
    if (empty()) {
      return;
    }

    const rectangle_t frame = getFrameRect();
    move(point.x - frame.pos.x, point.y - frame.pos.y);
  }

  void Composite::move(double dx, double dy)
  {
    for (auto &shape : shapes_) {
      shape->move(dx, dy);
    }
  }

  void Composite::scale(double coefficient)
  {
    if (empty()) {
      return;
    }

    if (coefficient <= 0.0) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    const point_t center = getFrameRect().pos;

    for (auto &shape : shapes_) {
      const rectangle_t frame = shape->getFrameRect();

      shape->move(center.x + (frame.pos.x - center.x) * coefficient, center.y + (frame.pos.y - center.y) * coefficient);

      shape->scale(coefficient);
    }
  }

  void Composite::preappend(const Shape &shape)
  {
    shapes_.insert(shapes_.begin(), std::unique_ptr< Shape >(shape.clone()));
  }

  void Composite::append(const Shape &shape)
  {
    shapes_.emplace_back(shape.clone());
  }

  void Composite::add(std::size_t index, const Shape &shape)
  {
    if (index > size()) {
      throw std::out_of_range("Composite index is out of range");
    }

    shapes_.insert(shapes_.begin() + index, std::unique_ptr< Shape >(shape.clone()));
  }

  Shape &Composite::first()
  {
    if (empty()) {
      throw std::out_of_range("Composite is empty");
    }
    return *shapes_.front();
  }

  const Shape &Composite::first() const
  {
    if (empty()) {
      throw std::out_of_range("Composite is empty");
    }
    return *shapes_.front();
  }

  Shape &Composite::last()
  {
    if (empty()) {
      throw std::out_of_range("Composite is empty");
    }
    return *shapes_.back();
  }

  const Shape &Composite::last() const
  {
    if (empty()) {
      throw std::out_of_range("Composite is empty");
    }
    return *shapes_.back();
  }

  Shape &Composite::at(std::size_t index)
  {
    if (index >= size()) {
      throw std::out_of_range("Composite index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &Composite::at(std::size_t index) const
  {
    if (index >= size()) {
      throw std::out_of_range("Composite index is out of range");
    }
    return *shapes_[index];
  }

  Shape &Composite::get(std::size_t index)
  {
    return at(index);
  }

  const Shape &Composite::get(std::size_t index) const
  {
    return at(index);
  }

  void Composite::remove(std::size_t index)
  {
    if (index >= size()) {
      throw std::out_of_range("Composite index is out of range");
    }
    shapes_.erase(shapes_.begin() + index);
  }

  void Composite::dropFirst()
  {
    if (!empty()) {
      shapes_.erase(shapes_.begin());
    }
  }

  void Composite::dropLast()
  {
    if (!empty()) {
      shapes_.pop_back();
    }
  }

  void Composite::clear()
  {
    shapes_.clear();
  }

  std::size_t Composite::size() const noexcept
  {
    return shapes_.size();
  }

  bool Composite::empty() const noexcept
  {
    return shapes_.empty();
  }
}
