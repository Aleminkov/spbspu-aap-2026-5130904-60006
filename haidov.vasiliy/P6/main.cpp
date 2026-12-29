#include <cstddef>
#include <iostream>

#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/diamond.hpp"
#include "../common/complex.hpp"

namespace haidov
{
  const int CORRECT_RESULT = 0;
  const int INPUT_ERROR = 1;
  const int MEMORY_ERROR = 2;

  const float rect1width = 10.0;
  const float rect1height = 30.0;
  const float rect1x = 5.0;
  const float rect1y = -0.3;

  const float rect2width = 5.0;
  const float rect2height = 12.25;
  const float rect2x = 1.2;
  const float rect2y = -2.14;

  const float sq1width = 5.0;
  const float sq1x = 1.0;
  const float sq1y = 2.0;

  const float sq2width = 7.8;
  const float sq2x = 5.98;
  const float sq2y = -60.3;

  const float diam1width = 3.5;
  const float diam1height = 4.6;
  const float diam1x = 8.0;
  const float diam1y = -5.34;

  const float diam2width = 0.87;
  const float diam2height = 9.35;
  const float diam2x = 1.52;
  const float diam2y = -4.2;

  void print(Complex& complex)
  {
    for (size_t i = 0; i < complex.size(); i++)
    {
      std::cout << complex.at(i) << "\n";
    }
  }

  void printRectangle(Complex& complex)
  {
    const float notMagicalNumber = 0.5;
    point_t low = complex.first().getFrameRect().pos;
    point_t up = low;
    for (size_t i = 0; i < complex.size(); ++i)
    {
      const rectangle_t rect = complex.get(i).getFrameRect();
      low.x = std::min(low.x, rect.pos.x - rect.width * notMagicalNumber);
      low.y = std::min(low.y, rect.pos.y - rect.height * notMagicalNumber);
      up.x = std::max(up.x, rect.pos.x + rect.width * notMagicalNumber);
      up.y = std::max(low.y, rect.pos.y + rect.height * notMagicalNumber);
    }
    const float width = up.x - low.x;
    const float height = up.y - low.y;
    std::cout << "Complex shape frame rect: { x: " << low.x + width * notMagicalNumber
              << ", y: " << low.y + height * notMagicalNumber << ", width: " << width << ", height: " << height
              << " }\n";
  }

  int lab()
  {
    const Rectangle rect1(rect1width, rect1height, {rect1x, rect1y});
    const Rectangle rect2(rect2width, rect2height, {rect2x, rect2y});
    const Square sq1(sq1width, {sq1x, sq1y});
    const Square sq2(sq2width, {sq1x, sq1y});
    const Diamond diam1(diam1width, diam1height, {diam1x, diam1y});
    const Diamond diam2(diam2width, diam2height, {diam2x, diam2y});
    Complex complex;
    complex.append(diam2);
    complex.add(diam1, 0);
    complex.preappend(rect1);
    complex.remove(0);
    complex.append(rect1);
    complex.append(rect2);
    complex.append(sq1);
    complex.append(sq2);
    print(complex);
    printRectangle(complex);
    float x = 0;
    float y = 0;
    float scale = 0;
    if (!(std::cin >> x >> y >> scale))
    {
      std::cerr << "Input error";
      return INPUT_ERROR;
    }
    if (scale < 0)
    {
      std::cerr << "Wrong scale";
      return INPUT_ERROR;
    }
    for (size_t i = 0; i < complex.size(); i++)
    {
      if (i % 2 == 0)
      {
        complex.get(i).move(x, y);
      }
      else
      {
        complex.get(i).move({x, y});
      }
      complex.get(i).scale(scale);
    }
    print(complex);
    printRectangle(complex);
    return CORRECT_RESULT;
  }
}

int main()
{
  return haidov::lab();
}
