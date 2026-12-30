#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/shape-utils.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/circle.hpp"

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

static void printFrame(std::ostream & out, const aleshin::rectangle_t & r)
{
  out << "[center: (" << r.pos.x << ", " << r.pos.y << ")";
  out << ", width: " << r.width << ", height: " << r.height << "]";
}

static void printInfo(std::ostream & out, const char * const title, const aleshin::Shape * const * const shapes)
{
  out << "=== " << title << " ===\n";
  for (std::size_t i = 0; i < SHAPES_COUNT; ++i)
  {
    out << "Shape " << i + 1 << ": area = " << shapes[i]->getArea() << ", frame = ";
    printFrame(out, shapes[i]->getFrameRect());
    out << "\n";
  }
  out << "Total area: " << aleshin::getTotalArea(shapes, SHAPES_COUNT) << "\n";
  out << "Total frame: ";
  printFrame(out, aleshin::getTotalFrameRect(shapes, SHAPES_COUNT));
  out << "\n";
}

static void deleteAll(aleshin::Shape * const * const shapes)
{
  for (std::size_t i = 0; i < SHAPES_COUNT; ++i)
  {
    delete shapes[i];
  }
}

int main()
{
  using namespace aleshin;

  Shape * shapes[SHAPES_COUNT] = {nullptr, nullptr, nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new Rectangle(point_t{0.0, 0.0}, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
    shapes[1] = new Rectangle(point_t{CORNERS_LEFT, CORNERS_BOTTOM}, point_t{CORNERS_RIGHT, CORNERS_TOP});
    shapes[2] = new Square(point_t{SQUARE_CENTER, SQUARE_CENTER}, SQUARE_SIDE);
    shapes[3] = new Circle(point_t{CIRCLE_CENTER, CIRCLE_CENTER}, CIRCLE_RADIUS);
    shapes[4] = new Circle(point_t{SMALL_CIRCLE_X, SMALL_CIRCLE_Y}, SMALL_CIRCLE_RADIUS);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    deleteAll(shapes);
    return EXIT_CODE_ERROR;
  }

  int result = EXIT_CODE_OK;
  try
  {
    printInfo(std::cout, "Before scaling", shapes);

    point_t p{0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter scale point (x y) and coefficient: ";
    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      result = EXIT_CODE_ERROR;
    }
    else
    {
      scaleAll(shapes, SHAPES_COUNT, p, k);
      printInfo(std::cout, "After scaling", shapes);
    }
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    result = EXIT_CODE_ERROR;
  }

  deleteAll(shapes);
  return result;
}
