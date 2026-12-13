#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace shcherbakov
{
  class Polygon final: public Shape
  {
  public:
    Polygon(const Polygon & other);
    Polygon(Polygon && other) noexcept;
    Polygon(const point_t * points, std::size_t count);
    ~Polygon() override;

    Polygon & operator=(const Polygon & other);
    Polygon & operator=(Polygon && other) noexcept;

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape * clone() const override;

  private:
    point_t * points_;
    std::size_t count_;

    static double doubledArea(const point_t * points, std::size_t count) noexcept;
    point_t center() const noexcept;
  };
}

#endif
