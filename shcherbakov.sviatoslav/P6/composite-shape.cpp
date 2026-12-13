#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>
#include "../common/shape.hpp"

shcherbakov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

shcherbakov::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr),
  size_(0),
  capacity_(other.size_)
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
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    throw;
  }
}

shcherbakov::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

shcherbakov::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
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
  try
  {
    ensureCapacity(size_ + 1);
  }
  catch (...)
  {
    delete cloned;
    throw;
  }
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = cloned;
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

void shcherbakov::CompositeShape::reserve(const std::size_t new_capacity)
{
  if (new_capacity <= capacity_)
  {
    return;
  }
  Shape ** const next = new Shape *[new_capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    next[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  capacity_ = new_capacity;
}

void shcherbakov::CompositeShape::shrink()
{
  if (size_ == capacity_)
  {
    return;
  }
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape ** const next = new Shape *[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    next[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  capacity_ = size_;
}

std::size_t shcherbakov::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

void shcherbakov::CompositeShape::swap(CompositeShape & other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void shcherbakov::CompositeShape::ensureCapacity(const std::size_t needed)
{
  if (needed <= capacity_)
  {
    return;
  }
  std::size_t next_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
  if (next_capacity < needed)
  {
    next_capacity = needed;
  }
  reserve(next_capacity);
}
