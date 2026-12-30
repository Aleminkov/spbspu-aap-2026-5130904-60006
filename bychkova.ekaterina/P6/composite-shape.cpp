#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace {
  constexpr std::size_t GROWTH_FACTOR = 2;
}

namespace bychkova {
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(std::size_t capacity):
    shapes_(capacity > 0 ? new Shape*[capacity] : nullptr),
    size_(0),
    capacity_(capacity)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(other.size_ > 0 ? new Shape*[other.size_] : nullptr),
    size_(0),
    capacity_(other.size_)
  {
    try {
      for (std::size_t i = 0; i < other.size_; ++i) {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    } catch (...) {
      clear();
      delete[] shapes_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other) {
      CompositeShape temp(other);
      swap(temp);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other) {
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void CompositeShape::preappend(const Shape* shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape* shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape* shape)
  {
    if (shape == nullptr) {
      throw std::invalid_argument("Shape pointer must not be null");
    }
    if (index > size_) {
      throw std::out_of_range("Index is out of range");
    }

    if (size_ == capacity_) {
      const std::size_t next_cap = (capacity_ == 0) ? 1 : (capacity_ * GROWTH_FACTOR);
      reserve(next_cap);
    }

    Shape* const cloned = shape->clone();
    for (std::size_t i = size_; i > index; --i) {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = cloned;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).last());
  }

  const Shape& CompositeShape::last() const
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index is out of range");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index is out of range");
    }
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
    shapes_[size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
      shapes_[i] = nullptr;
    }
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_) {
      return;
    }
    Shape** const next_shapes = new Shape*[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
      next_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = next_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (size_ == capacity_) {
      return;
    }
    if (size_ == 0) {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape** const next_shapes = new Shape*[size_];
    for (std::size_t i = 0; i < size_; ++i) {
      next_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = next_shapes;
    capacity_ = size_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
}
