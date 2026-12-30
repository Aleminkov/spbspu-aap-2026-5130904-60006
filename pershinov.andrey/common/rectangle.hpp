#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "./shape.hpp"

namespace pershinov {
  class Rectangle: public Shape, rectangle_t {
  public:
    Rectangle(double width, double height, point_t pos);
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t a) noexcept override;
    void move(double x, double y) noexcept override;
    void scale(double s) noexcept override;
    Shape *clone() const override;
  };
}
#endif
