#include "./composite-shape.hpp"
#include <stdexcept>
namespace pershinov {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}
  void CompositeShape::append(const Shape &shape)
  {
    Shape **const res = new Shape *[size_ + 1];
    for (std::size_t i = 0; i < size_; ++i) {
      res[i] = shapes_[i];
    }
    try {
      res[size_] = shape.clone();
    } catch (...) {
      delete[] res;
      throw;
    }
    delete[] shapes_;
    shapes_ = res;
    ++size_;
  }
  void CompositeShape::preappend(const Shape &shape)
  {
    Shape **const res = new Shape *[size_ + 1];
    try {
      res[0] = shape.clone();
    } catch (...) {
      delete[] res;
      throw;
    }
    for (std::size_t i = 0; i < size_; ++i) {
      res[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = res;
    ++size_;
  }
  void CompositeShape::add(const Shape &shape, std::size_t index)
  {
    if (index > size_) {
      throw std::out_of_range("Invalid insertion index");
    }
    Shape **const res = new Shape *[size_ + 1];
    for (std::size_t i = 0; i < index; ++i) {
      res[i] = shapes_[i];
    }
    for (std::size_t i = index; i < size_; ++i) {
      res[i + 1] = shapes_[i];
    }
    try {
      res[index] = shape.clone();
    } catch (...) {
      delete[] res;
      throw;
    }
    delete[] shapes_;
    shapes_ = res;
    ++size_;
  }
  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }
  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }
  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Invalid shape argument");
    }
    return get(index);
  }
  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Invalid shape argument");
    }
    return get(index);
  }
  Shape &CompositeShape::first()
  {
    if (empty()) {
      return at(0);
    }
    return *shapes_[0];
  }
  const Shape &CompositeShape::first() const
  {
    if (empty()) {
      return at(0);
    }
    return *shapes_[0];
  }
  Shape &CompositeShape::last()
  {
    if (empty()) {
      return at(0);
    }
    return *shapes_[size_ - 1];
  }
  const Shape &CompositeShape::last() const
  {
    if (empty()) {
      return at(0);
    }
    return *shapes_[size_ - 1];
  }
  bool CompositeShape::remove(std::size_t index)
  {
    if (index >= size_) {
      return false;
    }
    Shape **const res = new Shape *[size_];
    delete shapes_[index];
    for (std::size_t i = 0; i < index; ++i) {
      res[i] = shapes_[i];
    }
    for (std::size_t i = index + 1; i < size_; ++i) {
      res[i - 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = res;
    --size_;
    return true;
  }
  bool CompositeShape::dropFirst()
  {
    return remove(0);
  }
  bool CompositeShape::dropLast()
  {
    return remove(size_ - 1);
  }
  CompositeShape::CompositeShape(const CompositeShape &other)
  {
    Shape **const res = new Shape *[other.size_];
    std::size_t i = 0;
    try {
      for (; i < other.size_; ++i) {
        res[i] = other.shapes_[i]->clone();
      }
    } catch (...) {
      for (std::size_t j = 0; j < i; ++j) {
        delete res[j];
      }
      delete[] res;
      throw;
    }
    shapes_ = res;
    size_ = other.size_;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this == &other) {
      return *this;
    }
    Shape **const res = new Shape *[other.size_];
    std::size_t i = 0;
    try {
      for (; i < other.size_; ++i) {
        res[i] = other.shapes_[i]->clone();
      }
    } catch (...) {
      for (std::size_t j = 0; j < i; ++j) {
        delete res[j];
      }
      delete[] res;
      throw;
    }
    clear();
    shapes_ = res;
    size_ = other.size_;
    return *this;
  }
  CompositeShape::CompositeShape(CompositeShape &&other)
  {
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  CompositeShape &CompositeShape::operator=(CompositeShape &&other)
  {
    if (this == &other) {
      return *this;
    }
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    return *this;
  }
  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }
  std::size_t CompositeShape::size() const
  {
    return size_;
  }
  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
  CompositeShape::~CompositeShape()
  {
    clear();
  }
}
