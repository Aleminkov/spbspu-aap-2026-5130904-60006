#ifndef REGULAR_HPP
#define REGULAR_HPP

#include "shape.hpp"

namespace chizhova
{
  class Regular: public Shape
  {
  public:
    Regular(const point_t& center, double vertex_count, double radius = 1.0);
    Shape* clone() const override
    {
      return new Regular(*this);
    }
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t center_;
    double vertex_count_;
    double radius_;
  };
}

#endif
