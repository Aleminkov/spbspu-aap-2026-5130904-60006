#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "./shape.hpp"

namespace pershinov {
  class Square: public Shape, rectangle_t {
  public:
    Square(double side, point_t pos);
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t a) noexcept override;
    void move(double x, double y) noexcept override;
    void scale(double s) noexcept override;
    Shape *clone() const override;
  };
}
#endif
