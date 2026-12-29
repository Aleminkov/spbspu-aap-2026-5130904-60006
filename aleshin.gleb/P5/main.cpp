
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/shape-utils.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/circle.hpp"

namespace aleshin
{
  const int EXIT_CODE_OK = 0;
  const int EXIT_CODE_ERROR = 1;

  const std::size_t SHAPES_COUNT = 5;

  const double RECTANGLE_WIDTH = 4.0;
  const double RECTANGLE_HEIGHT = 2.0;
  const double CORNERS_LEFT = -3.0;
  const double CORNERS_BOTTOM = -1.0;
  const double CORNERS_RIGHT = -1.0;
  const double CORNERS_TOP = 3.0;
  const double SQUARE_CENTER = 5.0;
  const double SQUARE_SIDE = 2.0;
  const double CIRCLE_CENTER = -4.0;
  const double CIRCLE_RADIUS = 1.5;
  const double SMALL_CIRCLE_X = 2.0;
  const double SMALL_CIRCLE_Y = -3.0;
  const double SMALL_CIRCLE_RADIUS = 1.0;

  static void printFrame(std::ostream & out, const rectangle_t & r)
  {
    out << "[center: (" << r.pos.x << ", " << r.pos.y << ")";
    out << ", width: " << r.width << ", height: " << r.height << "]";
  }

  static void printInfo(std::ostream & out, const char * const title,
      const Shape * const * const shapes)
  {
    out << "=== " << title << " ===\n";

    for (std::size_t i = 0; i < SHAPES_COUNT; ++i)
    {
      out << "Shape " << i + 1 << ": area = " << shapes[i]->getArea()
          << ", frame = ";
      printFrame(out, shapes[i]->getFrameRect());
      out << "\n";
    }

    out << "Total area: " << getTotalArea(shapes, SHAPES_COUNT) << "\n";
    out << "Total frame: ";
    printFrame(out, getTotalFrameRect(shapes, SHAPES_COUNT));
    out << "\n";
  }

  static void deleteAll(Shape * const * const shapes)
  {
    for (std::size_t i = 0; i < SHAPES_COUNT; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  aleshin::Shape * shapes[aleshin::SHAPES_COUNT] =
      {nullptr, nullptr, nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new aleshin::Rectangle(aleshin::point_t{0.0, 0.0},
        aleshin::RECTANGLE_WIDTH, aleshin::RECTANGLE_HEIGHT);

    shapes[1] = new aleshin::Rectangle(
        aleshin::point_t{aleshin::CORNERS_LEFT, aleshin::CORNERS_BOTTOM},
        aleshin::point_t{aleshin::CORNERS_RIGHT, aleshin::CORNERS_TOP});

    shapes[2] = new aleshin::Square(
        aleshin::point_t{aleshin::SQUARE_CENTER, aleshin::SQUARE_CENTER},
        aleshin::SQUARE_SIDE);

    shapes[3] = new aleshin::Circle(
        aleshin::point_t{aleshin::CIRCLE_CENTER, aleshin::CIRCLE_CENTER},
        aleshin::CIRCLE_RADIUS);

    shapes[4] = new aleshin::Circle(
        aleshin::point_t{aleshin::SMALL_CIRCLE_X, aleshin::SMALL_CIRCLE_Y},
        aleshin::SMALL_CIRCLE_RADIUS);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    aleshin::deleteAll(shapes);
    return aleshin::EXIT_CODE_ERROR;
  }

  int result = aleshin::EXIT_CODE_OK;

  try
  {
    aleshin::printInfo(std::cout, "Before scaling", shapes);

    aleshin::point_t p{0.0, 0.0};
    double k = 0.0;

    std::cout << "Enter scale point (x y) and coefficient: ";

    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      result = aleshin::EXIT_CODE_ERROR;
    }
    else
    {
      aleshin::scaleAll(shapes, aleshin::SHAPES_COUNT, p, k);
      aleshin::printInfo(std::cout, "After scaling", shapes);
    }
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    result = aleshin::EXIT_CODE_ERROR;
  }

  aleshin::deleteAll(shapes);
  return result;
}
