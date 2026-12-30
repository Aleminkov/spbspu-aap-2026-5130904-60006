#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace bychkova {
  class Shape {
  public:
    virtual ~Shape() = default;

    virtual float getArea() const noexcept = 0;
    virtual rectangle_t getFrameRect() const noexcept = 0;

    virtual void move(const point_t& pos) noexcept = 0;
    virtual void move(float dx, float dy) noexcept = 0;

    virtual void scale(float coefficient) = 0;
    virtual Shape* clone() const = 0;
  };
}

#endif
