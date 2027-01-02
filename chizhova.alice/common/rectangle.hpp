#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace chizhova
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t& center, double width, double height);
    Shape* clone() const override
    {
      return new Rectangle(*this);
    }
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    rectangle_t frame_;
  };
}

#endif
