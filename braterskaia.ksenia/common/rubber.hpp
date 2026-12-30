#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace braterskaia
{
  class Rubber: public Shape
  {
  public:
    Rubber(const point_t& center, double outer_radius, double inner_radius, const point_t& inner_offset);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t pos_;
    double outer_radius_;
    double inner_radius_;
    point_t inner_offset_;
  };
}

#endif
