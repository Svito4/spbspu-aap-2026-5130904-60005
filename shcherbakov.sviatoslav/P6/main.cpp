#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "../common/base-types.hpp"
#include "../common/composite-shape.hpp"
#include "../common/diamond.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace shcherbakov
{
  void scaleShape(Shape & shape, const point_t & point, const double k)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(point_t{0, 0});
    const point_t moved = shape.getFrameRect().pos;
    const double dx = before.x - moved.x;
    const double dy = before.y - moved.y;
    shape.scale(k);
    shape.move(dx * k + point.x * (1 - k), dy * k + point.y * (1 - k));
  }

  void scaleAll(CompositeShape & shapes, const point_t & point, const double k)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("Empty shape");
    }
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Wrong scale");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleShape(shapes[i], point, k);
    }
  }

  double sumArea(const CompositeShape & shapes) noexcept
  {
    double total = 0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      total += shapes[i].getArea();
    }
    return total;
  }

  rectangle_t totalFrame(const CompositeShape & shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("Empty shape");
    }
    const rectangle_t first = shapes.first().getFrameRect();
    double min_x = first.pos.x - first.width / 2;
    double max_x = first.pos.x + first.width / 2;
    double min_y = first.pos.y - first.height / 2;
    double max_y = first.pos.y + first.height / 2;
    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes[i].getFrameRect();
      if (frame.pos.x - frame.width / 2 < min_x)
      {
        min_x = frame.pos.x - frame.width / 2;
      }
      if (frame.pos.x + frame.width / 2 > max_x)
      {
        max_x = frame.pos.x + frame.width / 2;
      }
      if (frame.pos.y - frame.height / 2 < min_y)
      {
        min_y = frame.pos.y - frame.height / 2;
      }
      if (frame.pos.y + frame.height / 2 > max_y)
      {
        max_y = frame.pos.y + frame.height / 2;
      }
    }
    return rectangle_t{max_x - min_x, max_y - min_y, point_t{(min_x + max_x) / 2, (min_y + max_y) / 2}};
  }

  void printRect(std::ostream & out, const rectangle_t & rect)
  {
    out << "(" << rect.width << ", " << rect.height << ", [" << rect.pos.x << ", " << rect.pos.y << "])";
  }

  void printAll(std::ostream & out, const CompositeShape & shapes, const char * const * const names)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      out << "  " << names[i] << ": area = " << shapes.at(i).getArea() << ", frame = ";
      printRect(out, shapes.at(i).getFrameRect());
      out << "\n";
    }
    out << "  Total area = " << sumArea(shapes) << "\n";
    out << "  Total frame = ";
    printRect(out, totalFrame(shapes));
    out << "\n";
  }
}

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
    base.append(diamond);
    base.preappend(rect);
    base.add(2, poly);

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
