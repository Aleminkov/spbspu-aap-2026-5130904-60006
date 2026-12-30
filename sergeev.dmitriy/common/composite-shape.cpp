#include "composite-shape.hpp"
#include <stdexcept>

sergeev::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

sergeev::CompositeShape::CompositeShape(const CompositeShape &other):
  CompositeShape()
{
  CompositeShape copy;
  if (!other.empty())
  {
    copy.shapes_ = new Shape *[other.size_];
    for (size_t i = 0; i < other.size_; ++i)
    {
      copy.shapes_[i] = other.shapes_[i]->clone();
      ++copy.size_;
    }
  }
  swap(copy);
}

sergeev::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  CompositeShape()
{
  swap(other);
}

sergeev::CompositeShape::~CompositeShape()
{
  clear();
}

sergeev::CompositeShape &sergeev::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

sergeev::CompositeShape &sergeev::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void sergeev::CompositeShape::swap(CompositeShape &other) noexcept
{
  Shape **const shapes = shapes_;
  const size_t count = size_;
  shapes_ = other.shapes_;
  size_ = other.size_;
  other.shapes_ = shapes;
  other.size_ = count;
}

void sergeev::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void sergeev::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void sergeev::CompositeShape::add(size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index");
  }
  Shape **const shapes = new Shape *[size_ + 1];
  try
  {
    shapes[index] = shape.clone();
  }
  catch (...)
  {
    delete[] shapes;
    throw;
  }
  for (size_t i = 0; i < index; ++i)
  {
    shapes[i] = shapes_[i];
  }
  for (size_t i = index; i < size_; ++i)
  {
    shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = shapes;
  ++size_;
}

sergeev::Shape &sergeev::CompositeShape::first()
{
  return at(0);
}

const sergeev::Shape &sergeev::CompositeShape::first() const
{
  return at(0);
}

sergeev::Shape &sergeev::CompositeShape::last()
{
  return at(size_ - 1);
}

const sergeev::Shape &sergeev::CompositeShape::last() const
{
  return at(size_ - 1);
}

sergeev::Shape &sergeev::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

const sergeev::Shape &sergeev::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

sergeev::Shape &sergeev::CompositeShape::get(size_t index)
{
  return *shapes_[index];
}

const sergeev::Shape &sergeev::CompositeShape::get(size_t index) const
{
  return *shapes_[index];
}

void sergeev::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid removal index");
  }
  delete shapes_[index];
  --size_;
  for (size_t i = index; i < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  shapes_[size_] = nullptr;
  if (empty())
  {
    clear();
  }
}

void sergeev::CompositeShape::dropFirst()
{
  remove(0);
}

void sergeev::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void sergeev::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t sergeev::CompositeShape::size() const noexcept
{
  return size_;
}

bool sergeev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
