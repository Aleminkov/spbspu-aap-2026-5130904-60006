#ifndef DEMO_HPP
#define DEMO_HPP

#include "ellipse.hpp"
#include "polygon.hpp"
#include "rectangle.hpp"

namespace sergeev
{
  struct DemoShapes
  {
    Rectangle rect1;
    Rectangle rect2;
    Ellipse ellipse;
    Polygon polygon;
    Polygon polygon_copy;
    DemoShapes();
  };
}

#endif
