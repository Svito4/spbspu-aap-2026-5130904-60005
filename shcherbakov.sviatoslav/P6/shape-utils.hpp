#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <iosfwd>
#include "../common/base-types.hpp"

namespace shcherbakov
{
  class CompositeShape;
  class Shape;

  void scaleShape(Shape & shape, const point_t & point, double k);
  void scaleAll(CompositeShape & shapes, const point_t & point, double k);
  double sumArea(const CompositeShape & shapes) noexcept;
  rectangle_t totalFrame(const CompositeShape & shapes);
  void printRect(std::ostream & out, const rectangle_t & rect);
  void printAll(std::ostream & out, const CompositeShape & shapes, const char * const * names);
}

#endif
