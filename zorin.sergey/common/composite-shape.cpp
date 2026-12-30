#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

zorin::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

zorin::CompositeShape::CompositeShape(const CompositeShape &other):
  CompositeShape()
{
  shapes_ = new Shape *[other.size_];
  while (size_ < other.size_) {
    shapes_[size_] = other.get(size_).clone();
    ++size_;
  }
}

zorin::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  CompositeShape()
{
  swap(other);
}

zorin::CompositeShape::~CompositeShape()
{
  clear();
}

zorin::CompositeShape &zorin::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other) {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

zorin::CompositeShape &zorin::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other) {
    clear();
    swap(other);
  }
  return *this;
}

void zorin::CompositeShape::swap(CompositeShape &other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

void zorin::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void zorin::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void zorin::CompositeShape::add(size_t index, const Shape &shape)
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion index");
  }
  Shape **const next = new Shape *[size_ + 1];
  try {
    next[index] = shape.clone();
  } catch (...) {
    delete[] next;
    throw;
  }
  for (size_t i = 0; i < size_; ++i) {
    next[i < index ? i : i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  ++size_;
}

bool zorin::CompositeShape::remove(size_t index) noexcept
{
  if (index >= size_) {
    return false;
  }
  delete shapes_[index];
  --size_;
  for (size_t i = index; i < size_; ++i) {
    shapes_[i] = shapes_[i + 1];
  }
  shapes_[size_] = nullptr;
  return true;
}

bool zorin::CompositeShape::dropFirst() noexcept
{
  return remove(0);
}

bool zorin::CompositeShape::dropLast() noexcept
{
  return !empty() && remove(size_ - 1);
}

void zorin::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t zorin::CompositeShape::size() const noexcept
{
  return size_;
}

bool zorin::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

zorin::Shape *const *zorin::CompositeShape::data() noexcept
{
  return shapes_;
}

zorin::Shape &zorin::CompositeShape::first()
{
  return at(0);
}

const zorin::Shape &zorin::CompositeShape::first() const
{
  return at(0);
}

zorin::Shape &zorin::CompositeShape::last()
{
  return at(size_ - 1);
}

const zorin::Shape &zorin::CompositeShape::last() const
{
  return at(size_ - 1);
}

zorin::Shape &zorin::CompositeShape::at(size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

const zorin::Shape &zorin::CompositeShape::at(size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

zorin::Shape &zorin::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const zorin::Shape &zorin::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}
