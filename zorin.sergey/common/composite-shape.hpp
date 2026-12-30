#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace zorin {
  class CompositeShape {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape();
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(size_t index, const Shape & shape);
    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(size_t index);
    const Shape & at(size_t index) const;
    Shape & get(size_t index) noexcept;
    const Shape & get(size_t index) const noexcept;
    bool remove(size_t index) noexcept;
    bool dropFirst() noexcept;
    bool dropLast() noexcept;
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;
    Shape * const * data() noexcept;

  private:
    Shape ** shapes_;
    size_t size_;
    void swap(CompositeShape & other) noexcept;
  };
}

#endif
