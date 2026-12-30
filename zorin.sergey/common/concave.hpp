#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include <cstddef>
#include "shape.hpp"

namespace zorin {
  class Concave: public Shape {
  public:
    Concave(const point_t & a, const point_t & b, const point_t & c, const point_t & d);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t points_[4];
    size_t center_;
  };
}

#endif
