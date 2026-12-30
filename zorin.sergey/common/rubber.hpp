#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace zorin {
  class Rubber: public Shape {
  public:
    Rubber(const point_t & outer, double r, const point_t & inner, double s);
    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t outer_;
    point_t inner_;
    double r_;
    double s_;
  };
}

#endif
