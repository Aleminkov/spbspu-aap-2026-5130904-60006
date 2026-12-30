#ifndef SHAPE_HPP
#define SHAPE_HPP
#include "./base-types.hpp"

namespace pershinov {
  class Shape {
  public:
    virtual double getArea() const noexcept = 0;
    virtual rectangle_t getFrameRect() const noexcept = 0;
    virtual void move(point_t a) noexcept = 0;
    virtual void move(double x, double y) noexcept = 0;
    virtual void scale(double) noexcept = 0;
    virtual Shape *clone() const = 0;
    virtual ~Shape() = default;
  };
}

#endif
