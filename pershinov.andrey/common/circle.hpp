#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "./shape.hpp"

namespace pershinov {
  class Circle: public Shape {
  public:
    Circle(double radius, point_t pos);
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t a) noexcept override;
    void move(double x, double y) noexcept override;
    void scale(double s) noexcept override;
    Shape *clone() const override;
  private:
    double radius_;
    point_t pos_;
  };
}
#endif
