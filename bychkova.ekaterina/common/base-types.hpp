#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace bychkova {
  struct point_t {
    float x, y;
  };

  struct rectangle_t {
    point_t pos;
    float width, height;
  };
}

#endif
