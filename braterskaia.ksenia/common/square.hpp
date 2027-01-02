#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace braterskaia
{
  class Square: public Shape
  {
  public:
    Square(const point_t& pos, double side);
    Square(double side);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t pos_;
    double side_;
  };
}

#endif
