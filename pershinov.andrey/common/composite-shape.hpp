#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include "./shape.hpp"
#include <cstddef>
namespace pershinov {
  class CompositeShape {
  public:
    CompositeShape();
    void append(const Shape &shape);
    void preappend(const Shape &shape);
    void clear();
    std::size_t size() const;
    bool empty() const;
    void add(const Shape &shape, std::size_t index);
    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    bool remove(std::size_t index);
    bool dropFirst();
    bool dropLast();
    CompositeShape(const CompositeShape &other);
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape(CompositeShape &&other);
    CompositeShape &operator=(CompositeShape &&other);
    ~CompositeShape();
  private:
    Shape **shapes_;
    std::size_t size_;
  };
}
#endif
