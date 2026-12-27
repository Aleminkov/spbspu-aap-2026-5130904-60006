#include "shapes/composite-shape.hpp"
#include <stdexcept>
#include <utility>

zakirov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

zakirov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(new Shape*[other.size_]),
  size_(0)
{
  try
  {
    while (size_ < other.size_)
    {
      shapes_[size_] = other.shapes_[size_]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

zakirov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

zakirov::CompositeShape::~CompositeShape()
{
  clear();
}

zakirov::CompositeShape& zakirov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    *this = std::move(copy);
  }
  return *this;
}

zakirov::CompositeShape& zakirov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
  return *this;
}

void zakirov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void zakirov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void zakirov::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Неверная позиция вставки");
  }
  Shape** const new_shapes = new Shape*[size_ + 1];
  try
  {
    new_shapes[index] = shape.clone();
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

zakirov::Shape& zakirov::CompositeShape::first()
{
  return at(0);
}

const zakirov::Shape& zakirov::CompositeShape::first() const
{
  return at(0);
}

zakirov::Shape& zakirov::CompositeShape::last()
{
  return at(getLastIndex());
}

const zakirov::Shape& zakirov::CompositeShape::last() const
{
  return at(getLastIndex());
}

zakirov::Shape& zakirov::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return *shapes_[index];
}

const zakirov::Shape& zakirov::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return *shapes_[index];
}

zakirov::Shape& zakirov::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const zakirov::Shape& zakirov::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

bool zakirov::CompositeShape::remove(std::size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  delete shapes_[index];
  for (std::size_t i = index; (i + 1) < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;
  return true;
}

bool zakirov::CompositeShape::dropFirst() noexcept
{
  return remove(0);
}

bool zakirov::CompositeShape::dropLast() noexcept
{
  return remove(getLastIndex());
}

void zakirov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t zakirov::CompositeShape::size() const noexcept
{
  return size_;
}

bool zakirov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

std::size_t zakirov::CompositeShape::getLastIndex() const
{
  return empty() ? 0 : size_ - 1;
}

void zakirov::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Неверный индекс фигуры");
  }
}
