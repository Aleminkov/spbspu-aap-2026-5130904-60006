#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>
#include "shape.hpp"

namespace bychkova {
  class Polygon: public Shape {
  public:
    Polygon(const point_t* vertices, std::size_t count);

    Polygon(const Polygon& other);
    Polygon& operator=(Polygon other);
    ~Polygon() override;

    float getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) noexcept override;
    void move(float dx, float dy) noexcept override;
    void scale(float coefficient) override;
    Shape* clone() const override;

  private:
    point_t* vertices_;
    std::size_t count_;
    point_t center_;

    void swap(Polygon& other) noexcept;
  };
}

#endif
