#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace haidov
{
  struct point_t
  {
    float x, y;
  };

  struct rectangle_t
  {
    float width, height;
    point_t pos;
  };
}

#endif
