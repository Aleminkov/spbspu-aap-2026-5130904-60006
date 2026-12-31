#include "composite-shape.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>
#include "shape-utilities.hpp"

chizhova::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.empty() ? nullptr : new Entry*[other.size_])
{
  try
  {
    while (size_ < other.size_)
    {
      const Shape* const shape = other.shapes_[size_]->shape;
      const std::size_t previous = find(other.shapes_, size_, shape);
      if (previous == size_)
      {
        shapes_[size_] = cloneEntry(*shape);
      }
      else
      {
        Entry* const entry = shapes_[previous];
        ++entry->references;
        shapes_[size_] = entry;
      }
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

chizhova::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

chizhova::CompositeShape& chizhova::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    *this = std::move(copy);
  }
  return *this;
}

chizhova::CompositeShape& chizhova::CompositeShape::operator=(CompositeShape&& other)
{
  if (this != &other)
  {
    checkNestedShapes(other.shapes_, other.size_);
    CompositeShape moved(std::move(other));
    std::swap(shapes_, moved.shapes_);
    std::swap(size_, moved.size_);
  }
  return *this;
}

chizhova::CompositeShape::~CompositeShape()
{
  clear();
}

void chizhova::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  Entry* const removed = shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  if (empty())
  {
    clear();
  }
  release(removed);
}

void chizhova::CompositeShape::dropFirst()
{
  remove(0);
}

void chizhova::CompositeShape::dropLast()
{
  remove(lastIndex());
}

void chizhova::CompositeShape::clear() noexcept
{
  Entry** const old_shapes = shapes_;
  const std::size_t old_size = size_;
  shapes_ = nullptr;
  size_ = 0;
  for (std::size_t i = 0; i < old_size; ++i)
  {
    release(old_shapes[i]);
  }
  delete[] old_shapes;
}

chizhova::Shape& chizhova::CompositeShape::first()
{
  return at(0);
}

const chizhova::Shape& chizhova::CompositeShape::first() const
{
  return at(0);
}

chizhova::Shape& chizhova::CompositeShape::last()
{
  return at(lastIndex());
}

const chizhova::Shape& chizhova::CompositeShape::last() const
{
  return at(lastIndex());
}

chizhova::Shape& chizhova::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return *shapes_[index]->shape;
}

const chizhova::Shape& chizhova::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return *shapes_[index]->shape;
}

chizhova::Shape& chizhova::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const chizhova::Shape& chizhova::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

std::size_t chizhova::CompositeShape::size() const noexcept
{
  return size_;
}

bool chizhova::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

std::size_t chizhova::CompositeShape::lastIndex() const
{
  if (empty())
  {
    throw std::out_of_range("The composite shape is empty.");
  }
  return size_ - 1;
}

void chizhova::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index.");
  }
}

namespace
{
  bool containsShape(const chizhova::Shape& shape, const chizhova::Shape* target)
  {
    if (&shape == target)
    {
      return true;
    }
    const auto* composite = dynamic_cast< const chizhova::PolymorphicCompositeShape* >(&shape);
    if (composite != nullptr)
    {
      for (std::size_t i = 0; i < composite->size(); ++i)
      {
        if (containsShape(composite->at(i), target))
        {
          return true;
        }
      }
    }
    return false;
  }
}

std::size_t chizhova::CompositeShape::find(Entry* const shapes[], std::size_t count, const Shape* shape)
{
  std::size_t index = 0;
  while (index < count && shapes[index]->shape != shape)
  {
    ++index;
  }
  return index;
}

void chizhova::CompositeShape::checkNestedShapes(Entry* const incoming[], std::size_t count) const
{
  const auto* target = dynamic_cast< const Shape* >(this);
  if (target == nullptr)
  {
    return;
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    if (containsShape(*incoming[i]->shape, target))
    {
      throw std::invalid_argument("A composite shape cannot contain itself.");
    }
  }
}

chizhova::CompositeShape chizhova::CompositeShape::share() const
{
  CompositeShape result;
  result.add(0, *this);
  return result;
}

std::size_t chizhova::CompositeShape::insert(
    std::size_t index, Entry* const incoming[], std::size_t count, bool distinct)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index.");
  }
  if (count > std::numeric_limits< std::size_t >::max() - size_)
  {
    throw std::length_error("Too many shapes.");
  }
  checkNestedShapes(incoming, count);
  const std::size_t total = size_ + count;
  Entry** const result = total == 0 ? nullptr : new Entry*[total];
  std::size_t kept = 0;
  std::size_t insertion = 0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    if (!distinct || find(result, kept, shapes_[i]->shape) == kept)
    {
      result[kept++] = shapes_[i];
      if (i < index)
      {
        ++insertion;
      }
    }
  }
  const std::size_t existing = kept;
  for (std::size_t i = 0; i < count; ++i)
  {
    if (!distinct || find(result, kept, incoming[i]->shape) == kept)
    {
      result[kept++] = incoming[i];
    }
  }
  if (insertion != existing && existing != kept)
  {
    std::rotate(result + insertion, result + existing, result + kept);
  }
  for (std::size_t i = 0; i < kept; ++i)
  {
    ++result[i]->references;
  }
  clear();
  shapes_ = result;
  size_ = kept;
  return total - kept;
}

chizhova::CompositeShape::Entry* chizhova::CompositeShape::cloneEntry(const Shape& shape)
{
  Shape* const copy = shape.clone();
  try
  {
    return new Entry{copy, 1};
  }
  catch (...)
  {
    delete copy;
    throw;
  }
}

void chizhova::CompositeShape::release(Entry* entry) noexcept
{
  if (--entry->references == 0)
  {
    delete entry->shape;
    delete entry;
  }
}

std::size_t chizhova::CompositeShape::insertCopy(std::size_t index, const Shape& shape, bool distinct)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index.");
  }
  Entry* const copy = cloneEntry(shape);
  std::size_t removed = 0;
  try
  {
    removed = insert(index, &copy, 1, distinct);
  }
  catch (...)
  {
    release(copy);
    throw;
  }
  release(copy);
  return removed;
}

void chizhova::CompositeShape::add(std::size_t index, const Shape& shape)
{
  insertCopy(index, shape, false);
}

void chizhova::CompositeShape::add(std::size_t index, const CompositeShape& other)
{
  insert(index, other.shapes_, other.size_, false);
}

void chizhova::CompositeShape::add(std::size_t index, CompositeShape&& other)
{
  add(index, other);
  if (this != &other)
  {
    other.clear();
  }
}

chizhova::CompositeShape chizhova::CompositeShape::add(std::size_t index, const Shape& shape) const
{
  CompositeShape result = share();
  result.add(index, shape);
  return result;
}

chizhova::CompositeShape chizhova::CompositeShape::add(std::size_t index, const CompositeShape& other) const
{
  CompositeShape result = share();
  result.add(index, other);
  return result;
}

chizhova::CompositeShape chizhova::CompositeShape::add(std::size_t index, CompositeShape&& other) const
{
  CompositeShape result = share();
  if (this == &other)
  {
    result.add(index, other);
  }
  else
  {
    result.add(index, std::move(other));
  }
  return result;
}

std::size_t chizhova::CompositeShape::mergeAt(std::size_t index, const Shape& shape)
{
  const std::size_t found = find(shapes_, size_, &shape);
  if (found == size_)
  {
    return insertCopy(index, shape, true);
  }
  return insert(index, shapes_ + found, 1, true);
}

std::size_t chizhova::CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
{
  return insert(index, other.shapes_, other.size_, true);
}

std::size_t chizhova::CompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
{
  const std::size_t removed = mergeAt(index, other);
  if (this != &other)
  {
    other.clear();
  }
  return removed;
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::mergeAt(std::size_t index, const Shape& shape) const
{
  CompositeShape result = share();
  const std::size_t removed = result.mergeAt(index, shape);
  return {std::move(result), removed};
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::mergeAt(
    std::size_t index, const CompositeShape& other) const
{
  CompositeShape result = share();
  const std::size_t removed = result.mergeAt(index, other);
  return {std::move(result), removed};
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::mergeAt(std::size_t index, CompositeShape&& other) const
{
  CompositeShape result = share();
  const std::size_t removed = this == &other ? result.mergeAt(index, other) : result.mergeAt(index, std::move(other));
  return {std::move(result), removed};
}

std::size_t chizhova::CompositeShape::merge()
{
  return insert(size_, nullptr, 0, true);
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::merge() const
{
  CompositeShape result = share();
  const std::size_t removed = result.merge();
  return {std::move(result), removed};
}

void chizhova::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

chizhova::CompositeShape chizhova::CompositeShape::append(const Shape& shape) const
{
  return add(size_, shape);
}

void chizhova::CompositeShape::append(const CompositeShape& other)
{
  add(size_, other);
}

chizhova::CompositeShape chizhova::CompositeShape::append(const CompositeShape& other) const
{
  return add(size_, other);
}

void chizhova::CompositeShape::append(CompositeShape&& other)
{
  add(size_, std::move(other));
}

chizhova::CompositeShape chizhova::CompositeShape::append(CompositeShape&& other) const
{
  return add(size_, std::move(other));
}

void chizhova::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

chizhova::CompositeShape chizhova::CompositeShape::preappend(const Shape& shape) const
{
  return add(0, shape);
}

void chizhova::CompositeShape::preappend(const CompositeShape& other)
{
  add(0, other);
}

chizhova::CompositeShape chizhova::CompositeShape::preappend(const CompositeShape& other) const
{
  return add(0, other);
}

void chizhova::CompositeShape::preappend(CompositeShape&& other)
{
  add(0, std::move(other));
}

chizhova::CompositeShape chizhova::CompositeShape::preappend(CompositeShape&& other) const
{
  return add(0, std::move(other));
}

std::size_t chizhova::CompositeShape::merge(const Shape& shape)
{
  return mergeAt(size_, shape);
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::merge(const Shape& shape) const
{
  return mergeAt(size_, shape);
}

std::size_t chizhova::CompositeShape::merge(const CompositeShape& other)
{
  return mergeAt(size_, other);
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::merge(const CompositeShape& other) const
{
  return mergeAt(size_, other);
}

std::size_t chizhova::CompositeShape::merge(CompositeShape&& other)
{
  return mergeAt(size_, std::move(other));
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::merge(CompositeShape&& other) const
{
  return mergeAt(size_, std::move(other));
}

std::size_t chizhova::CompositeShape::premerge(const Shape& shape)
{
  return mergeAt(0, shape);
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::premerge(const Shape& shape) const
{
  return mergeAt(0, shape);
}

std::size_t chizhova::CompositeShape::premerge(const CompositeShape& other)
{
  return mergeAt(0, other);
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::premerge(const CompositeShape& other) const
{
  return mergeAt(0, other);
}

std::size_t chizhova::CompositeShape::premerge(CompositeShape&& other)
{
  return mergeAt(0, std::move(other));
}

chizhova::CompositeShape::MergeResult chizhova::CompositeShape::premerge(CompositeShape&& other) const
{
  return mergeAt(0, std::move(other));
}

namespace
{
  std::size_t countLeaves(const chizhova::Shape& shape)
  {
    const auto* composite = dynamic_cast< const chizhova::PolymorphicCompositeShape* >(&shape);
    if (composite == nullptr)
    {
      return 1;
    }
    std::size_t count = 0;
    for (std::size_t i = 0; i < composite->size(); ++i)
    {
      const std::size_t child_count = countLeaves(composite->at(i));
      if (child_count > std::numeric_limits< std::size_t >::max() - count)
      {
        throw std::length_error("Too many nested shapes.");
      }
      count += child_count;
    }
    return count;
  }

  chizhova::PolymorphicCompositeShape* asComposite(chizhova::Shape& shape)
  {
    return dynamic_cast< chizhova::PolymorphicCompositeShape* >(&shape);
  }

  const chizhova::PolymorphicCompositeShape* asComposite(const chizhova::Shape& shape)
  {
    return dynamic_cast< const chizhova::PolymorphicCompositeShape* >(&shape);
  }

  template< class ShapeType >
  void collectLeaves(ShapeType& shape, ShapeType* leaves[], std::size_t& count)
  {
    auto* const composite = asComposite(shape);
    if (composite != nullptr)
    {
      for (std::size_t i = 0; i < composite->size(); ++i)
      {
        collectLeaves(composite->at(i), leaves, count);
      }
    }
    else if (std::find(leaves, leaves + count, &shape) == leaves + count)
    {
      leaves[count++] = &shape;
    }
  }

  template< class ShapeType, class Action >
  void withLeaves(ShapeType& shape, Action action)
  {
    ShapeType** const leaves = new ShapeType*[countLeaves(shape)];
    try
    {
      std::size_t count = 0;
      collectLeaves(shape, leaves, count);
      action(leaves, count);
    }
    catch (...)
    {
      delete[] leaves;
      throw;
    }
    delete[] leaves;
  }

  void translateLeaves(chizhova::Shape* const leaves[], std::size_t count, double dx, double dy)
  {
    chizhova::detail::validatePoint({dx, dy});
    for (std::size_t i = 0; i < count; ++i)
    {
      leaves[i]->move(dx, dy);
    }
  }
}

chizhova::Shape* chizhova::PolymorphicCompositeShape::clone() const
{
  return new PolymorphicCompositeShape(*this);
}

double chizhova::PolymorphicCompositeShape::getArea() const
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size(); ++i)
  {
    total_area += at(i).getArea();
  }
  return detail::finiteResult(total_area);
}

chizhova::rectangle_t chizhova::PolymorphicCompositeShape::getFrameRect() const
{
  rectangle_t frame{};
  withLeaves(static_cast< const Shape& >(*this),
      [&frame](const Shape* const leaves[], std::size_t count)
      {
        frame = getGroupFrame(leaves, count);
      });
  return frame;
}

void chizhova::PolymorphicCompositeShape::move(const point_t& position)
{
  detail::validatePoint(position);
  withLeaves(static_cast< Shape& >(*this),
      [&position](Shape* const leaves[], std::size_t count)
      {
        if (count != 0)
        {
          const point_t center = getGroupFrame(leaves, count).pos;
          translateLeaves(leaves, count, position.x - center.x, position.y - center.y);
        }
      });
}

void chizhova::PolymorphicCompositeShape::move(double dx, double dy)
{
  withLeaves(static_cast< Shape& >(*this),
      [dx, dy](Shape* const leaves[], std::size_t count)
      {
        translateLeaves(leaves, count, dx, dy);
      });
}

void chizhova::PolymorphicCompositeShape::scale(double factor)
{
  detail::validatePositive(factor, "The scale factor must be positive and finite.");
  withLeaves(static_cast< Shape& >(*this),
      [factor](Shape* const leaves[], std::size_t count)
      {
        if (count != 0)
        {
          const point_t center = getGroupFrame(leaves, count).pos;
          scaleShapes(leaves, count, center, factor);
        }
      });
}
