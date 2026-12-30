#include "composite.hpp"
#include <stdexcept>

aleshin::Composite::Composite():
  items_(nullptr),
  size_(0)
{}

aleshin::Composite::Composite(const Composite &other):
  items_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }

  Shape **const copied = new Shape *[other.size_];
  std::size_t copied_count = 0;

  try
  {
    for (; copied_count < other.size_; ++copied_count)
    {
      copied[copied_count] = other.items_[copied_count]->clone();
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < copied_count; ++i)
    {
      delete copied[i];
    }

    delete[] copied;
    throw;
  }

  items_ = copied;
  size_ = other.size_;
}

aleshin::Composite::Composite(Composite &&other) noexcept:
  items_(other.items_),
  size_(other.size_)
{
  other.items_ = nullptr;
  other.size_ = 0;
}

aleshin::Composite::~Composite()
{
  clear();
}

aleshin::Composite &aleshin::Composite::operator=(Composite other)
{
  swap(other);
  return *this;
}

void aleshin::Composite::swap(Composite &other) noexcept
{
  Shape **const temp_items = items_;
  items_ = other.items_;
  other.items_ = temp_items;

  const std::size_t temp_size = size_;
  size_ = other.size_;
  other.size_ = temp_size;
}

void aleshin::Composite::insert(const std::size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("composite insertion index is out of range");
  }

  Shape *const copied_shape = shape.clone();
  Shape **updated = nullptr;

  try
  {
    updated = new Shape *[size_ + 1];
  }
  catch (...)
  {
    delete copied_shape;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    updated[i] = items_[i];
  }

  updated[index] = copied_shape;

  for (std::size_t i = index; i < size_; ++i)
  {
    updated[i + 1] = items_[i];
  }

  delete[] items_;
  items_ = updated;
  ++size_;
}

void aleshin::Composite::append(const Shape &shape)
{
  insert(size_, shape);
}

void aleshin::Composite::preappend(const Shape &shape)
{
  insert(0, shape);
}

void aleshin::Composite::add(const std::size_t index, const Shape &shape)
{
  insert(index, shape);
}

aleshin::Shape &aleshin::Composite::first()
{
  if (empty())
  {
    throw std::out_of_range("composite is empty");
  }

  return *items_[0];
}

const aleshin::Shape &aleshin::Composite::first() const
{
  if (empty())
  {
    throw std::out_of_range("composite is empty");
  }

  return *items_[0];
}

aleshin::Shape &aleshin::Composite::last()
{
  if (empty())
  {
    throw std::out_of_range("composite is empty");
  }

  return *items_[size_ - 1];
}

const aleshin::Shape &aleshin::Composite::last() const
{
  if (empty())
  {
    throw std::out_of_range("composite is empty");
  }

  return *items_[size_ - 1];
}

aleshin::Shape &aleshin::Composite::at(const std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("composite index is out of range");
  }

  return *items_[index];
}

const aleshin::Shape &aleshin::Composite::at(const std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("composite index is out of range");
  }

  return *items_[index];
}

aleshin::Shape &aleshin::Composite::get(const std::size_t index)
{
  return at(index);
}

const aleshin::Shape &aleshin::Composite::get(const std::size_t index) const
{
  return at(index);
}

void aleshin::Composite::remove(const std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("composite index is out of range");
  }

  Shape *const removed = items_[index];
  Shape **updated = nullptr;

  if (size_ > 1)
  {
    updated = new Shape *[size_ - 1];

    for (std::size_t i = 0; i < index; ++i)
    {
      updated[i] = items_[i];
    }

    for (std::size_t i = index + 1; i < size_; ++i)
    {
      updated[i - 1] = items_[i];
    }
  }

  delete removed;
  delete[] items_;
  items_ = updated;
  --size_;
}

void aleshin::Composite::dropFirst()
{
  if (!empty())
  {
    remove(0);
  }
}

void aleshin::Composite::dropLast()
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void aleshin::Composite::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete items_[i];
  }

  delete[] items_;
  items_ = nullptr;
  size_ = 0;
}

std::size_t aleshin::Composite::size() const noexcept
{
  return size_;
}

bool aleshin::Composite::empty() const noexcept
{
  return size_ == 0;
}
