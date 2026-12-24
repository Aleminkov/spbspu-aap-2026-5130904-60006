#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "../common/shape.hpp"

namespace belova {
  class Concave: public Shape {
  public:
    Concave(const point_t &concave_point, const point_t &point2, const point_t &point3, const point_t &point4);
    point_t getCenter() const;
    double getArea() const override;
    Shape *clone() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t &point) override;
    void move(double dx, double dy) override;

    void scale(double coefficient) override;

  private:
    point_t points_[4];
  };
}
#endif
