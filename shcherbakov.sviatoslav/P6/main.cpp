#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"
#include "shape-utils.hpp"

int main()
{
  const shcherbakov::point_t pts[4] = {
      {0, 0},
      {4, 0},
      {1, 1},
      {0, 4},
  };

  try
  {
    const shcherbakov::Rectangle rect(4, 2, {1, 2});
    const shcherbakov::Diamond diamond({-2, 3}, 4, 2);
    const shcherbakov::Polygon original(pts, 4);
    shcherbakov::Polygon poly_copy(original);
    const shcherbakov::Polygon poly(std::move(poly_copy));

    shcherbakov::CompositeShape base;
    base.reserve(3);
    base.append(diamond);
    base.preappend(rect);
    base.add(2, poly);
    base.shrink();

    shcherbakov::CompositeShape copied(base);
    shcherbakov::CompositeShape shapes(std::move(copied));

    const char * const names[3] = {"R", "D", "P"};

    std::cout << "Before:\n";
    shcherbakov::printAll(std::cout, shapes, names);
    std::cout << "Enter x, y and scale:\n";

    shcherbakov::point_t point{0, 0};
    double k = 0;
    if (!(std::cin >> point.x >> point.y >> k))
    {
      std::cerr << "Input error\n";
      return 1;
    }
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0)
    {
      std::cerr << "Wrong scale\n";
      return 1;
    }

    shcherbakov::scaleAll(shapes, point, k);
    std::cout << "After:\n";
    shcherbakov::printAll(std::cout, shapes, names);
  }
  catch (const std::exception & err)
  {
    std::cerr << err.what() << "\n";
    return 1;
  }
  return 0;
}
