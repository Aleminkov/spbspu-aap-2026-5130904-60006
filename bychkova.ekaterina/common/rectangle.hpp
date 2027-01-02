#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace bychkova {
  class Rectangle: public Shape {
  public:
    Rectangle(point_t pos, float width, float height);

    float getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) noexcept override;
    void move(float dx, float dy) noexcept override;
    void scale(float coefficient) override;
    Shape* clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
