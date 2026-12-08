#include "./composite-shape.hpp"

#include <stdexcept>
#include <utility>

semin::CompositeShape::CompositeShape(const semin::CompositeShape &other)
{
  if (other.empty())
  {
    return;
  }

  shapes_ = new semin::Shape *[other.size_];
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

semin::CompositeShape::CompositeShape(semin::CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

semin::CompositeShape::~CompositeShape()
{
  clear();
}

semin::CompositeShape &semin::CompositeShape::operator=(const semin::CompositeShape &other)
{
  if (this != &other)
  {
    semin::CompositeShape copy(other);
    *this = std::move(copy);
  }
  return *this;
}

semin::CompositeShape &semin::CompositeShape::operator=(semin::CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

void semin::CompositeShape::preappend(const semin::Shape &shape)
{
  add(0, shape);
}

void semin::CompositeShape::append(const semin::Shape &shape)
{
  add(size_, shape);
}

void semin::CompositeShape::add(std::size_t index, const semin::Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Insertion index exceeds composite size");
  }

  semin::Shape **const new_shapes = new semin::Shape *[size_ + 1];
  try
  {
    new_shapes[index] = shape.clone();
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }

  for (std::size_t position = 0; position < index; ++position)
  {
    new_shapes[position] = shapes_[position];
  }
  for (std::size_t position = index; position < size_; ++position)
  {
    new_shapes[position + 1] = shapes_[position];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

semin::Shape &semin::CompositeShape::first()
{
  return at(0);
}

const semin::Shape &semin::CompositeShape::first() const
{
  return at(0);
}

semin::Shape &semin::CompositeShape::last()
{
  return at(empty() ? 0 : size_ - 1);
}

const semin::Shape &semin::CompositeShape::last() const
{
  return at(empty() ? 0 : size_ - 1);
}

semin::Shape &semin::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const semin::Shape &semin::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

semin::Shape &semin::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const semin::Shape &semin::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

bool semin::CompositeShape::remove(std::size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  delete shapes_[index];
  for (std::size_t position = index + 1; position < size_; ++position)
  {
    shapes_[position - 1] = shapes_[position];
  }
  --size_;
  shapes_[size_] = nullptr;
  return true;
}

void semin::CompositeShape::dropFirst() noexcept
{
  remove(0);
}

void semin::CompositeShape::dropLast() noexcept
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void semin::CompositeShape::clear() noexcept
{
  for (std::size_t index = 0; index < size_; ++index)
  {
    delete shapes_[index];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t semin::CompositeShape::size() const noexcept
{
  return size_;
}

bool semin::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void semin::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Shape index exceeds composite bounds");
  }
}
