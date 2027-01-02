#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace aleshin
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t center, double width, double height);
    Rectangle(point_t left_bottom, point_t right_top);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    rectangle_t rect_;
  };
}

#endif
