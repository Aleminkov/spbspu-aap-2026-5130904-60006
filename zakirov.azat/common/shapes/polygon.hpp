#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>
#include "../shape.hpp"

namespace zakirov
{
  class Polygon final: public Shape
  {
  public:
    Polygon(const Polygon& other);
    Polygon(const point_t* points, std::size_t size);
    ~Polygon() override;
    Polygon& operator=(const Polygon&) = delete;

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    point_t* offsets_;
    std::size_t size_;
    point_t center_;
    double area_;
  };
}

#endif
