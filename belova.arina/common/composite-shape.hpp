#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include <vector>

#include "shape.hpp"

namespace belova {
  class Composite: public Shape {
  public:
    Composite() = default;
    Composite(const Composite &other);
    Composite(Composite &&other) noexcept = default;
    Composite &operator=(const Composite &other);
    Composite &operator=(Composite &&other) noexcept = default;
    ~Composite() override = default;

    Shape *clone() const override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t &point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(std::size_t index, const Shape &shape);

    Shape &first();
    const Shape &first() const;

    Shape &last();
    const Shape &last() const;

    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;

    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    std::vector< std::unique_ptr< Shape > > shapes_;
  };
}
#endif
