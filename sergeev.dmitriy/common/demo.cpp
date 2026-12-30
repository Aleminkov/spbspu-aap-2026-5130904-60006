#include "demo.hpp"

namespace sergeev
{
  static const double rectangle1X = 5.0;
  static const double rectangle1Y = -0.3;
  static const double rectangle1Width = 10.0;
  static const double rectangle1Height = 30.0;
  static const double rectangle2X = 1.2;
  static const double rectangle2Y = -2.14;
  static const double rectangle2Width = 5.0;
  static const double rectangle2Height = 12.25;
  static const double ellipseX = -3.0;
  static const double ellipseY = 2.0;
  static const double ellipseRadiusX = 3.0;
  static const double ellipseRadiusY = 2.0;
  static const point_t vertices[] = {{0, 0}, {4, 0}, {4, 1}, {1, 1}, {1, 4}, {0, 4}};
  static const size_t vertexCount = sizeof(vertices) / sizeof(vertices[0]);
}

sergeev::DemoShapes::DemoShapes():
  rect1({rectangle1X, rectangle1Y}, rectangle1Width, rectangle1Height),
  rect2({rectangle2X, rectangle2Y}, rectangle2Width, rectangle2Height),
  ellipse({ellipseX, ellipseY}, ellipseRadiusX, ellipseRadiusY),
  polygon(vertices, vertexCount),
  polygon_copy(polygon)
{
  const double polygonMoveX = -5.0;
  const double polygonMoveY = -5.0;
  polygon_copy.move(polygonMoveX, polygonMoveY);
}
