#include "composite-shape.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include "shape-utilities.hpp"

chizhova::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(std::make_unique< ShapePtr[] >(other.size_)),
  size_(other.size_)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    const std::size_t previous = find(other.shapes_.get(), i, other.shapes_[i].get());
    if (previous == i)
    {
      shapes_[i] = other.shapes_[i]->clone();
    }
    else
    {
      shapes_[i] = shapes_[previous];
    }
  }
}

chizhova::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(std::move(other.shapes_)),
  size_(other.size_)
{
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

chizhova::CompositeShape& chizhova::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    auto moved = std::move(other.shapes_);
    const std::size_t count = other.size_;
    other.size_ = 0;
    shapes_ = std::move(moved);
    size_ = count;
  }
  return *this;
}

void chizhova::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = std::move(shapes_[i + 1]);
  }
  --size_;
  shapes_[size_].reset();
  if (empty())
  {
    clear();
  }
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
  shapes_.reset();
  size_ = 0;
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
  return *shapes_[index];
}

const chizhova::Shape& chizhova::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return *shapes_[index];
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

  template< class Collection >
  auto makeView(Collection& collection) -> std::unique_ptr< decltype (&collection.first())[] >
  {
    using Pointer = decltype(&collection.first());
    auto shapes = std::make_unique< Pointer[] >(collection.size());
    for (std::size_t i = 0; i < collection.size(); ++i)
    {
      shapes[i] = &collection.at(i);
    }
    return shapes;
  }
}

std::size_t chizhova::CompositeShape::find(const ShapePtr* shapes, std::size_t count, const Shape* shape)
{
  std::size_t index = 0;
  while (index < count && shapes[index].get() != shape)
  {
    ++index;
  }
  return index;
}

void chizhova::CompositeShape::checkNestedShapes(const ShapePtr* incoming, std::size_t count) const
{
  const auto* target = dynamic_cast< const Shape* >(this);
  if (target == nullptr)
  {
    return;
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    if (containsShape(*incoming[i], target))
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
    std::size_t index, const ShapePtr* incoming, std::size_t count, bool distinct)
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
  auto result = std::make_unique< ShapePtr[] >(total);
  std::size_t kept = 0;
  std::size_t insertion = 0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    if (!distinct || find(result.get(), kept, shapes_[i].get()) == kept)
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
    if (!distinct || find(result.get(), kept, incoming[i].get()) == kept)
    {
      result[kept++] = incoming[i];
    }
  }
  if (insertion != existing && existing != kept)
  {
    std::rotate(result.get() + insertion, result.get() + existing, result.get() + kept);
  }
  shapes_ = std::move(result);
  size_ = kept;
  return total - kept;
}

void chizhova::CompositeShape::add(std::size_t index, const Shape& shape)
{
  const ShapePtr copy(shape.clone());
  insert(index, &copy, 1, false);
}

void chizhova::CompositeShape::add(std::size_t index, const CompositeShape& other)
{
  insert(index, other.shapes_.get(), other.size_, false);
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
  const std::size_t found = find(shapes_.get(), size_, &shape);
  const ShapePtr pointer = found == size_ ? ShapePtr(shape.clone()) : shapes_[found];
  return insert(index, &pointer, 1, true);
}

std::size_t chizhova::CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
{
  return insert(index, other.shapes_.get(), other.size_, true);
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

std::unique_ptr< chizhova::Shape*[] > chizhova::CompositeShape::getView()
{
  return makeView(*this);
}

std::unique_ptr< const chizhova::Shape*[] > chizhova::CompositeShape::getView() const
{
  return makeView(*this);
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

  template< class ShapeType >
  void collectLeaves(ShapeType& shape, ShapeType* leaves[], std::size_t& count)
  {
    using Composite = typename std::conditional< std::is_const< ShapeType >::value,
        const chizhova::PolymorphicCompositeShape, chizhova::PolymorphicCompositeShape >::type;
    auto* composite = dynamic_cast< Composite* >(&shape);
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

  template< class ShapeType >
  std::pair< std::unique_ptr< ShapeType*[] >, std::size_t > makeLeafView(ShapeType& shape)
  {
    auto leaves = std::make_unique< ShapeType*[] >(countLeaves(shape));
    std::size_t count = 0;
    collectLeaves(shape, leaves.get(), count);
    return {std::move(leaves), count};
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

std::unique_ptr< chizhova::Shape > chizhova::PolymorphicCompositeShape::clone() const
{
  return std::make_unique< PolymorphicCompositeShape >(*this);
}

double chizhova::PolymorphicCompositeShape::getArea() const
{
  const auto shapes = getView();
  return getTotalArea(shapes.get(), size());
}

chizhova::rectangle_t chizhova::PolymorphicCompositeShape::getFrameRect() const
{
  const auto leaves = makeLeafView(static_cast< const Shape& >(*this));
  return getGroupFrame(leaves.first.get(), leaves.second);
}

void chizhova::PolymorphicCompositeShape::move(const point_t& position)
{
  detail::validatePoint(position);
  const auto leaves = makeLeafView(static_cast< Shape& >(*this));
  if (leaves.second != 0)
  {
    const point_t center = getGroupFrame(leaves.first.get(), leaves.second).pos;
    translateLeaves(leaves.first.get(), leaves.second, position.x - center.x, position.y - center.y);
  }
}

void chizhova::PolymorphicCompositeShape::move(double dx, double dy)
{
  const auto leaves = makeLeafView(static_cast< Shape& >(*this));
  translateLeaves(leaves.first.get(), leaves.second, dx, dy);
}

void chizhova::PolymorphicCompositeShape::scale(double factor)
{
  detail::validatePositive(factor, "The scale factor must be positive and finite.");
  const auto leaves = makeLeafView(static_cast< Shape& >(*this));
  if (leaves.second != 0)
  {
    const point_t center = getGroupFrame(leaves.first.get(), leaves.second).pos;
    scaleShapes(leaves.first.get(), leaves.second, center, factor);
  }
}
