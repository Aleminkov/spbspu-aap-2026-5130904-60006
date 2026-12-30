#include <cmath>
#include <cstddef>
#include <iostream>
#include "../common/shapes/ellipse.hpp"
#include "../common/shapes/polygon.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/composite-shape.hpp"

namespace zakirov
{
  const int ERROR_INPUT = 1;
  const int ERROR_INTERNAL = 2;
  const double IDENTITY_SCALE = 1.0;

  void createShapes(CompositeShape& shapes);
  bool readCoordinate(std::istream& input, double& value);
  bool readScale(std::istream& input, point_t& pos, double& coefficient);
  rectangle_t getBounds(const CompositeShape& shapes);
  point_t scalePoint(point_t point, point_t pos, double coefficient);
  bool scaleShapes(CompositeShape& shapes, rectangle_t& bounds, point_t pos, double coefficient);
  bool checkOutput();
  void printMeasurements(double area, const rectangle_t& frame);
  void printShapes(const CompositeShape& shapes, const rectangle_t& bounds);
}

void zakirov::createShapes(CompositeShape& shapes)
{
  const rectangle_t RECTANGLE_FRAME = {4.0, 2.0, {1.0, 1.0}};
  const point_t ELLIPSE_CENTER = {-2.0, 1.0};
  const double ELLIPSE_RADIUS_X = 2.0;
  const double ELLIPSE_RADIUS_Y = 1.0;
  const point_t POLYGON_POINTS[] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 2.0}, {0.0, 4.0}};
  const std::size_t POLYGON_SIZE = sizeof(POLYGON_POINTS) / sizeof(POLYGON_POINTS[0]);

  const Rectangle rectangle(RECTANGLE_FRAME.width, RECTANGLE_FRAME.height, RECTANGLE_FRAME.pos);
  const Ellipse ellipse(ELLIPSE_CENTER, ELLIPSE_RADIUS_X, ELLIPSE_RADIUS_Y);
  const Polygon polygon(POLYGON_POINTS, POLYGON_SIZE);

  shapes.append(rectangle);
  shapes.append(ellipse);
  shapes.append(polygon);
}

bool zakirov::readCoordinate(std::istream& input, double& value)
{
  if (!(input >> value) || !std::isfinite(value))
  {
    return false;
  }
  const int separator = input.get();
  return (separator == ' ') || (separator == '\t') || (separator == '\n') || (separator == '\r');
}

bool zakirov::readScale(std::istream& input, point_t& pos, double& coefficient)
{
  if (!readCoordinate(input, pos.x) || !readCoordinate(input, pos.y))
  {
    return false;
  }
  if (!(input >> coefficient) || !std::isfinite(coefficient) || (coefficient <= 0.0))
  {
    return false;
  }
  char extra = '\0';
  while (input.get(extra) && (extra != '\n'))
  {
    if ((extra != ' ') && (extra != '\t') && (extra != '\r'))
    {
      return false;
    }
  }
  return !input.bad();
}

zakirov::rectangle_t zakirov::getBounds(const CompositeShape& shapes)
{
  const double half = 0.5;
  point_t lower = shapes.first().getFrameRect().pos;
  point_t upper = lower;
  for (std::size_t i = 0; i < shapes.size(); ++i)
  {
    const rectangle_t frame = shapes.get(i).getFrameRect();
    lower.x = std::fmin(lower.x, frame.pos.x - frame.width * half);
    lower.y = std::fmin(lower.y, frame.pos.y - frame.height * half);
    upper.x = std::fmax(upper.x, frame.pos.x + frame.width * half);
    upper.y = std::fmax(upper.y, frame.pos.y + frame.height * half);
  }
  const double width = upper.x - lower.x;
  const double height = upper.y - lower.y;
  return {width, height, {lower.x + width * half, lower.y + height * half}};
}

zakirov::point_t zakirov::scalePoint(point_t point, point_t pos, double coefficient)
{
  const double dx = point.x - pos.x;
  const double dy = point.y - pos.y;
  if (coefficient < IDENTITY_SCALE)
  {
    return {pos.x + dx * coefficient, pos.y + dy * coefficient};
  }
  const double growth = coefficient - IDENTITY_SCALE;
  return {point.x + dx * growth, point.y + dy * growth};
}

bool zakirov::scaleShapes(CompositeShape& shapes, rectangle_t& bounds, point_t pos, double coefficient)
{
  if (coefficient == IDENTITY_SCALE)
  {
    return true;
  }
  double total = 0.0;
  for (std::size_t i = 0; i < shapes.size(); ++i)
  {
    Shape& shape = shapes.get(i);
    const point_t target = scalePoint(shape.getFrameRect().pos, pos, coefficient);
    if (!std::isfinite(target.x) || !std::isfinite(target.y))
    {
      return false;
    }
    shape.move({0.0, 0.0});
    shape.scale(coefficient);
    const point_t offset = shape.getFrameRect().pos;
    shape.move(target.x - offset.x, target.y - offset.y);

    const double area = shape.getArea();
    total += area;
    if ((area <= 0.0) || !std::isfinite(total))
    {
      return false;
    }
  }
  bounds.pos = scalePoint(bounds.pos, pos, coefficient);
  bounds.width *= coefficient;
  bounds.height *= coefficient;
  return true;
}

bool zakirov::checkOutput()
{
  if (!std::cout.flush())
  {
    std::cerr << "Ошибка вывода\n";
    return false;
  }
  return true;
}

void zakirov::printMeasurements(double area, const rectangle_t& frame)
{
  std::cout << area << ", рамка: ширина = " << frame.width << ", высота = " << frame.height;
  std::cout << ", центр = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

void zakirov::printShapes(const CompositeShape& shapes, const rectangle_t& bounds)
{
  double total = 0.0;
  for (std::size_t i = 0; i < shapes.size(); ++i)
  {
    const Shape& shape = shapes.get(i);
    const double area = shape.getArea();
    total += area;
    std::cout << "Фигура " << (i + 1) << ": площадь = ";
    printMeasurements(area, shape.getFrameRect());
  }
  std::cout << "Суммарная площадь = ";
  printMeasurements(total, bounds);
}

int main()
{
  try
  {
    zakirov::CompositeShape shapes;
    zakirov::createShapes(shapes);
    zakirov::rectangle_t bounds = zakirov::getBounds(shapes);
    std::cout << "Фигуры: 1 — прямоугольник, 2 — эллипс, 3 — многоугольник\n";
    std::cout << "До масштабирования:\n";
    zakirov::printShapes(shapes, bounds);
    std::cout << "Введите координаты точки и коэффициент масштабирования:\n";
    if (!zakirov::checkOutput())
    {
      return zakirov::ERROR_INTERNAL;
    }

    zakirov::point_t pos{};
    double coefficient = 0.0;
    if (!zakirov::readScale(std::cin, pos, coefficient))
    {
      std::cerr << "Нужны две координаты и положительный коэффициент\n";
      return zakirov::ERROR_INPUT;
    }
    if (!zakirov::scaleShapes(shapes, bounds, pos, coefficient))
    {
      std::cerr << "Результат масштабирования выходит за пределы точности\n";
      return zakirov::ERROR_INPUT;
    }

    std::cout << "После масштабирования:\n";
    zakirov::printShapes(shapes, bounds);
    if (!zakirov::checkOutput())
    {
      return zakirov::ERROR_INTERNAL;
    }
  }
  catch (...)
  {
    std::cerr << "Ошибка при работе с фигурами\n";
    return zakirov::ERROR_INTERNAL;
  }
  return 0;
}
