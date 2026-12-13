#include "shape-utils.hpp"

#include <cmath>
#include <cstddef>
#include <ostream>
#include <stdexcept>
#include "composite-shape.hpp"
#include "../common/shape.hpp"

void shcherbakov::scaleShape(Shape & shape, const point_t & point, const double k)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(point_t{0, 0});
  const point_t moved = shape.getFrameRect().pos;
  const double dx = before.x - moved.x;
  const double dy = before.y - moved.y;
  shape.scale(k);
  shape.move(dx * k + point.x * (1 - k), dy * k + point.y * (1 - k));
}

void shcherbakov::scaleAll(CompositeShape & shapes, const point_t & point, const double k)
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

double shcherbakov::sumArea(const CompositeShape & shapes) noexcept
{
  double total = 0;
  for (std::size_t i = 0; i < shapes.size(); ++i)
  {
    total += shapes[i].getArea();
  }
  return total;
}

shcherbakov::rectangle_t shcherbakov::totalFrame(const CompositeShape & shapes)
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

void shcherbakov::printRect(std::ostream & out, const rectangle_t & rect)
{
  out << "(" << rect.width << ", " << rect.height << ", [" << rect.pos.x << ", " << rect.pos.y << "])";
}

void shcherbakov::printAll(
    std::ostream & out, const CompositeShape & shapes, const char * const * const names)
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
