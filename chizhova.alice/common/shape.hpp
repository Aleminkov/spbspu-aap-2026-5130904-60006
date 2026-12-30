#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <cmath>
#include <memory>
#include <stdexcept>
#include "base-types.hpp"

namespace chizhova
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual std::unique_ptr< Shape > clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& position) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double factor) = 0;
  };

  namespace detail
  {
    constexpr double pi = 3.14159265358979323846;

    inline void validatePoint(const point_t& point)
    {
      if (!std::isfinite(point.x) || !std::isfinite(point.y))
      {
        throw std::invalid_argument("Coordinates must be finite.");
      }
    }

    inline void validatePositive(double value, const char* message)
    {
      if (!std::isfinite(value) || value <= 0.0)
      {
        throw std::invalid_argument(message);
      }
    }

    inline double finiteResult(double value)
    {
      if (!std::isfinite(value))
      {
        throw std::overflow_error("The result is outside the double range.");
      }
      return value;
    }

    inline double scaledLength(double length, double factor)
    {
      const double result = finiteResult(length * factor);
      if (result == 0.0)
      {
        throw std::underflow_error("The scaled length rounds to zero.");
      }
      return result;
    }
  }
}

#endif
