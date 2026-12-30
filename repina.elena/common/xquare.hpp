#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace repina {
    class Xquare: public Shape {
    public:
        Xquare(double length, point_t pos);
        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(point_t end) override;
        void move(double dx, double dy) override;
        void scale(double k) override;

    private:
        double length_;
        point_t pos_;
    };
}

#endif
