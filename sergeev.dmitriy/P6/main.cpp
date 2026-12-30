#include <exception>
#include <iostream>

#include "../common/shape-operations.hpp"
#include "../common/demo.hpp"

#include "../common/composite-shape.hpp"

int main()
{
  try
  {
    const sergeev::DemoShapes demo;
    sergeev::CompositeShape composite;
    composite.append(demo.rect2);
    composite.preappend(demo.rect1);
    composite.append(demo.polygon);
    const size_t ellipseIndex = 2;
    composite.add(ellipseIndex, demo.ellipse);
    composite.append(demo.polygon_copy);

    const size_t count = composite.size();
    sergeev::Shape **const shapes = new sergeev::Shape *[count];
    for (size_t i = 0; i < count; ++i)
    {
      shapes[i] = &composite.get(i);
    }

    int result = 0;
    try
    {
      result = sergeev::runDemo(shapes, count);
    }
    catch (...)
    {
      delete[] shapes;
      throw;
    }
    delete[] shapes;
    return result;
  }
  catch (const std::exception &error)
  {
    std::cerr << error.what() << '\n';
    return 2;
  }
}
