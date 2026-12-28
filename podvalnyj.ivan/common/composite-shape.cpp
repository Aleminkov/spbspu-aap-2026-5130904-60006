#include "composite-shape.hpp"
#include <stdexcept>

podvalnyj::CompositeShape::~CompositeShape()
{
  clear();
}

podvalnyj::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(other.empty() ? nullptr : new Shape *[other.size_])
{
  try
  {
    for (; size_ < other.size_; ++size_)
    {
      shapes_[size_] = other.get(size_).clone();
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

podvalnyj::CompositeShape::CompositeShape(CompositeShape &&other) noexcept
{
  swap(other);
}

podvalnyj::CompositeShape &podvalnyj::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

podvalnyj::CompositeShape &podvalnyj::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void podvalnyj::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void podvalnyj::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void podvalnyj::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index");
  }

  Shape **const expanded = new Shape *[size_ + 1];
  try
  {
    expanded[index] = shape.clone();
  }
  catch (...)
  {
    delete[] expanded;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    expanded[i] = shapes_[i];
  }
  for (std::size_t i = index; i < size_; ++i)
  {
    expanded[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = expanded;
  ++size_;
}

void podvalnyj::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;
  if (empty())
  {
    clear();
  }
}

void podvalnyj::CompositeShape::dropFirst()
{
  remove(0);
}

void podvalnyj::CompositeShape::dropLast()
{
  remove(lastIndex());
}

void podvalnyj::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

podvalnyj::Shape &podvalnyj::CompositeShape::first()
{
  return at(0);
}

const podvalnyj::Shape &podvalnyj::CompositeShape::first() const
{
  return at(0);
}

podvalnyj::Shape &podvalnyj::CompositeShape::last()
{
  return get(lastIndex());
}

const podvalnyj::Shape &podvalnyj::CompositeShape::last() const
{
  return get(lastIndex());
}

podvalnyj::Shape &podvalnyj::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const podvalnyj::Shape &podvalnyj::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

podvalnyj::Shape &podvalnyj::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const podvalnyj::Shape &podvalnyj::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

std::size_t podvalnyj::CompositeShape::size() const noexcept
{
  return size_;
}

bool podvalnyj::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void podvalnyj::CompositeShape::swap(CompositeShape &other) noexcept
{
  Shape **const shapes = shapes_;
  const std::size_t size = size_;
  shapes_ = other.shapes_;
  size_ = other.size_;
  other.shapes_ = shapes;
  other.size_ = size;
}

void podvalnyj::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
}

std::size_t podvalnyj::CompositeShape::lastIndex() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return size_ - 1;
}
