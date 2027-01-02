#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace bychkova {
  class Diamond: public Shape {
  public:
    Diamond(point_t center, float horizontal_diagonal, float vertical_diagonal);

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
