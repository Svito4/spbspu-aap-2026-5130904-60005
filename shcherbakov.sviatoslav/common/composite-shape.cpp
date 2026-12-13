#include "composite-shape.hpp"

#include <stdexcept>
#include <type_traits>
#include <utility>
#include "shape.hpp"

shcherbakov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

shcherbakov::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(other.size_ > 0 ? new std::add_pointer< Shape >::type[other.size_] : nullptr),
  size_(0)
{
  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

shcherbakov::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

shcherbakov::CompositeShape::~CompositeShape()
{
  clear();
}

shcherbakov::CompositeShape & shcherbakov::CompositeShape::operator=(const CompositeShape & other)
{
  CompositeShape copy(other);
  swap(copy);
  return *this;
}

shcherbakov::CompositeShape & shcherbakov::CompositeShape::operator=(CompositeShape && other) noexcept
{
  if (this != &other)
  {
    CompositeShape moved(std::move(other));
    swap(moved);
  }
  return *this;
}

shcherbakov::Shape & shcherbakov::CompositeShape::operator[](const std::size_t index) noexcept
{
  return *shapes_[index];
}

const shcherbakov::Shape & shcherbakov::CompositeShape::operator[](const std::size_t index) const noexcept
{
  return *shapes_[index];
}

void shcherbakov::CompositeShape::preappend(const Shape & shape)
{
  add(0, shape);
}

void shcherbakov::CompositeShape::append(const Shape & shape)
{
  add(size_, shape);
}

void shcherbakov::CompositeShape::add(const std::size_t index, const Shape & shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Bad index");
  }
  Shape * const cloned = shape.clone();
  Shape ** next = nullptr;
  try
  {
    next = new std::add_pointer< Shape >::type[size_ + 1];
  }
  catch (...)
  {
    delete cloned;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = shapes_[i];
  }
  next[index] = cloned;
  for (std::size_t i = index; i < size_; ++i)
  {
    next[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  ++size_;
}

shcherbakov::Shape & shcherbakov::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("Empty shape");
  }
  return *shapes_[0];
}

const shcherbakov::Shape & shcherbakov::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("Empty shape");
  }
  return *shapes_[0];
}

shcherbakov::Shape & shcherbakov::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("Empty shape");
  }
  return *shapes_[size_ - 1];
}

const shcherbakov::Shape & shcherbakov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Empty shape");
  }
  return *shapes_[size_ - 1];
}

shcherbakov::Shape & shcherbakov::CompositeShape::at(const std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Bad index");
  }
  return *shapes_[index];
}

const shcherbakov::Shape & shcherbakov::CompositeShape::at(const std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Bad index");
  }
  return *shapes_[index];
}

void shcherbakov::CompositeShape::remove(const std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Bad index");
  }
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
}

void shcherbakov::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::out_of_range("Empty shape");
  }
  remove(0);
}

void shcherbakov::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Empty shape");
  }
  delete shapes_[size_ - 1];
  --size_;
}

void shcherbakov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t shcherbakov::CompositeShape::size() const noexcept
{
  return size_;
}

bool shcherbakov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void shcherbakov::CompositeShape::swap(CompositeShape & other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
