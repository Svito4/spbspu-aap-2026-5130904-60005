#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace shcherbakov
{
  class Rectangle final: public Shape
  {
  public:
    Rectangle(double width, double height, const point_t & pos);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape * clone() const override;

  private:
    double width_;
    double height_;
    point_t pos_;
  };
}

#endif
