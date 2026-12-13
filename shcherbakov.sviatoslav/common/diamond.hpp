#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace shcherbakov
{
  class Diamond final: public Shape
  {
  public:
    Diamond(const point_t & pos, double diag_x, double diag_y);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape * clone() const override;

  private:
    point_t pos_;
    double diag_x_;
    double diag_y_;
  };
}

#endif
