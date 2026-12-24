#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "../common/shape.hpp"

namespace belova {
  class Rectangle: public Shape {
  public:
    Rectangle(double width, double height, const point_t &center);
    point_t getCenter() const;
    double getArea() const override;
    Shape *clone() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t &point) override;
    void move(double dx, double dy) override;

    void scale(double coefficient) override;

  private:
    double width_;
    double height_;
    point_t center_;
  };
}
#endif
