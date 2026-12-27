#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace podvalnyj
{
  class CompositeShape
  {
  public:
    CompositeShape() = default;
    ~CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(std::size_t index, const Shape &shape);
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index) noexcept;
    const Shape &get(std::size_t index) const noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape **shapes_ = nullptr;
    std::size_t size_ = 0;

    void swap(CompositeShape &other) noexcept;
    void checkIndex(std::size_t index) const;
    std::size_t lastIndex() const;
  };
}

#endif
