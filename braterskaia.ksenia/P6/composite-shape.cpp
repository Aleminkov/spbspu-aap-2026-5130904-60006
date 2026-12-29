#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace braterskaia
{
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    CompositeShape()
  {
    if (other.empty())
    {
      return;
    }
    reserve(other.size_);
    try
    {
      for (; size_ < other.size_; ++size_)
      {
        shapes_[size_] = other.shapes_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    CompositeShape()
  {
    swap(other);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      CompositeShape moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insert position");
    }
    reserve(size_ + 1);
    Shape* const cloned = shape.clone();
    for (std::size_t i = size_; i > index; --i)
    {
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
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return get(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return get(size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid index");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid index");
    }
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid index");
    }
    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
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
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  Shape* const* CompositeShape::data() noexcept
  {
    return shapes_;
  }

  const Shape* const* CompositeShape::data() const noexcept
  {
    return shapes_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape** const new_shapes = new Shape*[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }
}
