#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include <cstddef>
#include "shape.hpp"

namespace repina {
    class Concave: public Shape {
    public:
        Concave(point_t cord1, point_t cord2, point_t cord3, point_t cord4);
        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(point_t end) override;
        void move(double dx, double dy) override;
        void scale(double k) override;

    private:
        static constexpr std::size_t vertex_count_ = 4;
        point_t arr_[vertex_count_];
        std::size_t center_index_ = 0;
    };
}

#endif
