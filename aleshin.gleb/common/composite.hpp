#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP

#include <cstddef>
#include "shape.hpp"

namespace aleshin
{
  class Composite
  {
  public:
    Composite();
    Composite(const Composite & other);
    Composite(Composite && other) noexcept;
    ~Composite();

    Composite & operator=(Composite other);
    void swap(Composite & other) noexcept;

    void append(const Shape & shape);
    void preappend(const Shape & shape);
    void add(std::size_t index, const Shape & shape);

    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    Shape & get(std::size_t index);
    const Shape & get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape ** items_;
    std::size_t size_;

    void insert(std::size_t index, const Shape & shape);
  };
}

#endif
