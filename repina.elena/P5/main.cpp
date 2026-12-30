#include <iostream>
#include <cstddef>
#include <stdexcept>
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"

namespace repina {
  constexpr std::size_t len_shapes = 3;
  constexpr int input_error = 1;
  constexpr double midpoint_divisor = 2.0;

  static bool checkInput()
  {
    if (std::cin.fail()) {
      std::cerr << "Input error\n";
      return false;
    }
    return true;
  }

  static rectangle_t allFrame(const Shape* const shapes[])
  {
    const rectangle_t first_frame = shapes[0]->getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width / midpoint_divisor;
    double max_x = first_frame.pos.x + first_frame.width / midpoint_divisor;
    double min_y = first_frame.pos.y - first_frame.height / midpoint_divisor;
    double max_y = first_frame.pos.y + first_frame.height / midpoint_divisor;

    for (std::size_t i = 0; i < len_shapes; i++) {
      const rectangle_t frame = shapes[i]->getFrameRect();

      const double left_x = frame.pos.x - frame.width / midpoint_divisor;
      const double right_x = frame.pos.x + frame.width / midpoint_divisor;

      if (left_x < min_x) {
        min_x = left_x;
      }
      if (right_x > max_x) {
        max_x = right_x;
      }

      const double left_y = frame.pos.y - frame.height / midpoint_divisor;
      const double right_y = frame.pos.y + frame.height / midpoint_divisor;

      if (left_y < min_y) {
        min_y = left_y;
      }
      if (right_y > max_y) {
        max_y = right_y;
      }
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t pos{
      (min_x + max_x) / midpoint_divisor,
      (min_y + max_y) / midpoint_divisor
    };

    return {width, height, pos};
  }

  static void scaleShapes(Shape* const shapes[], point_t newpoint, double k)
  {
    if (k <= 0) {
      throw std::invalid_argument("k must be greater than 0.");
    }

    for (std::size_t i = 0; i < len_shapes; i++) {
      const rectangle_t before = shapes[i]->getFrameRect();
      shapes[i]->move(newpoint);
      const rectangle_t after = shapes[i]->getFrameRect();

      const double dx = before.pos.x - after.pos.x;
      const double dy = before.pos.y - after.pos.y;

      shapes[i]->scale(k);
      shapes[i]->move(dx * k, dy * k);
    }
  }

  static void printShapes(const Shape* const shapes[])
  {
    double sum = 0.0;

    for (std::size_t i = 0; i < len_shapes; i++) {
      const double area = shapes[i]->getArea();
      sum += area;
      std::cout << area << "\n";

      const rectangle_t frame = shapes[i]->getFrameRect();
      std::cout << frame.width << " " << frame.height
          << " " << frame.pos.x << " " << frame.pos.y << "\n";
    }

    std::cout << sum << "\n";

    const rectangle_t total_frame = allFrame(shapes);
    std::cout << total_frame.width << " " << total_frame.height
        << " " << total_frame.pos.x << " " << total_frame.pos.y << "\n";
  }
}

int main()
{
  constexpr double concave_extent = 4.0;
  constexpr double concave_inner = 1.0;

  const repina::point_t arr[] = {
    {0.0, 0.0},
    {concave_extent, 0.0},
    {concave_inner, concave_inner},
    {0.0, concave_extent}
  };

  constexpr double rect_width = 3.0;
  constexpr double rect_height = 5.0;
  constexpr repina::point_t rect_pos{3.0, 4.0};

  constexpr double square_length = 3.0;
  constexpr repina::point_t square_pos{4.0, 5.0};

  repina::Rectangle rect(rect_width, rect_height, rect_pos);
  repina::Xquare square{square_length, square_pos};
  repina::Concave concave(arr[0], arr[1], arr[2], arr[3]);

  repina::Shape* const shapes[repina::len_shapes]{&rect, &square, &concave};
  repina::printShapes(shapes);

  repina::point_t newp{0.0, 0.0};
  std::cin >> newp.x >> newp.y;

  if (!repina::checkInput()) {
    return repina::input_error;
  }

  double k = 0.0;
  std::cin >> k;

  if (!repina::checkInput()) {
    return repina::input_error;
  }

  try {
    repina::scaleShapes(shapes, newp, k);
  } catch (const std::invalid_argument& e) {
    std::cerr << e.what() << "\n";
    return repina::input_error;
  }

  repina::printShapes(shapes);
  return 0;
}
