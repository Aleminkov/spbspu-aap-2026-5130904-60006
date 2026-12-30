#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/shape-utils.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/circle.hpp"
#include "../common/composite.hpp"

namespace
{
  const int exitCodeOk = 0;
  const int exitCodeError = 1;
  const double half = 2.0;

  void printFrame(std::ostream &out, const aleshin::rectangle_t &frame)
  {
    out << "[center: (" << frame.pos.x << ", " << frame.pos.y << ")";
    out << ", width: " << frame.width << ", height: " << frame.height << "]";
  }

  double getCompositeArea(const aleshin::Composite &shapes)
  {
    double total = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      total += shapes.get(i).getArea();
    }

    return total;
  }

  aleshin::rectangle_t getCompositeFrameRect(const aleshin::Composite &shapes)
  {
    if (shapes.empty())
    {
      return aleshin::rectangle_t{0.0, 0.0, aleshin::point_t{0.0, 0.0}};
    }

    const aleshin::rectangle_t first = shapes.first().getFrameRect();

    double min_x = first.pos.x - first.width / half;
    double max_x = first.pos.x + first.width / half;
    double min_y = first.pos.y - first.height / half;
    double max_y = first.pos.y + first.height / half;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const aleshin::rectangle_t frame = shapes.get(i).getFrameRect();
      const double left = frame.pos.x - frame.width / half;
      const double right = frame.pos.x + frame.width / half;
      const double bottom = frame.pos.y - frame.height / half;
      const double top = frame.pos.y + frame.height / half;

      min_x = left < min_x ? left : min_x;
      max_x = right > max_x ? right : max_x;
      min_y = bottom < min_y ? bottom : min_y;
      max_y = top > max_y ? top : max_y;
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const aleshin::point_t center{(min_x + max_x) / half, (min_y + max_y) / half};

    return aleshin::rectangle_t{width, height, center};
  }

  void printInfo(std::ostream &out, const char *const title, const aleshin::Composite &shapes)
  {
    out << "=== " << title << " ===\n";

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const aleshin::Shape &shape = shapes.get(i);
      out << "Shape " << i + 1 << ": area = " << shape.getArea() << ", frame = ";
      printFrame(out, shape.getFrameRect());
      out << "\n";
    }

    out << "Total area: " << getCompositeArea(shapes) << "\n";
    out << "Total frame: ";
    printFrame(out, getCompositeFrameRect(shapes));
    out << "\n";
  }

  void scaleAll(aleshin::Composite &shapes, const aleshin::point_t p, const double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("scale coefficient must be positive");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      aleshin::scaleAbout(shapes.get(i), p, k);
    }
  }
}

int main()
{
  using namespace aleshin;

  try
  {
    const double rectangleWidth = 4.0;
    const double rectangleHeight = 2.0;
    const double cornersLeft = -3.0;
    const double cornersBottom = -1.0;
    const double cornersRight = -1.0;
    const double cornersTop = 3.0;
    const double squareCenter = 5.0;
    const double squareSide = 2.0;
    const double circleCenter = -4.0;
    const double circleRadius = 1.5;
    const double smallCircleX = 2.0;
    const double smallCircleY = -3.0;
    const double smallCircleRadius = 1.0;

    const Rectangle rectangle(point_t{0.0, 0.0}, rectangleWidth, rectangleHeight);
    const point_t leftBottom{cornersLeft, cornersBottom};
    const point_t rightTop{cornersRight, cornersTop};
    const Rectangle rectangleByCorners(leftBottom, rightTop);
    const Square square(point_t{squareCenter, squareCenter}, squareSide);
    const Circle circle(point_t{circleCenter, circleCenter}, circleRadius);
    const point_t smallCircleCenter{smallCircleX, smallCircleY};
    const Circle smallCircle(smallCircleCenter, smallCircleRadius);

    Composite shapes;
    shapes.append(rectangle);
    shapes.append(rectangleByCorners);
    shapes.append(square);
    shapes.append(circle);
    shapes.append(smallCircle);

    printInfo(std::cout, "Before scaling", shapes);

    point_t p{0.0, 0.0};
    double k = 0.0;

    std::cout << "Enter scale point (x y) and coefficient: ";

    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      return exitCodeError;
    }

    scaleAll(shapes, p, k);
    printInfo(std::cout, "After scaling", shapes);
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return exitCodeError;
  }

  return exitCodeOk;
}
