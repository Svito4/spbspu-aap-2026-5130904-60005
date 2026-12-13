#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

namespace shcherbakov
{
  class Shape;

  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape();

    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;
    Shape & operator[](std::size_t index) noexcept;
    const Shape & operator[](std::size_t index) const noexcept;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(std::size_t index, const Shape & shape);

    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape ** shapes_;
    std::size_t size_;

    void swap(CompositeShape & other) noexcept;
  };
}

#endif
