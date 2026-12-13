#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

shcherbakov::Rectangle::Rectangle(const double width, const double height, const point_t & pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y) || !std::isfinite(width_) || !std::isfinite(height_))
  {
    throw std::invalid_argument("Wrong rectangle");
  }
  if (width_ <= 0 || height_ <= 0)
  {
    throw std::invalid_argument("Wrong size");
  }
}

double shcherbakov::Rectangle::getArea() const noexcept
{
  return width_ * height_;
}

shcherbakov::rectangle_t shcherbakov::Rectangle::getFrameRect() const noexcept
{
  return rectangle_t{width_, height_, pos_};
}

void shcherbakov::Rectangle::move(const point_t & pos) noexcept
{
  pos_ = pos;
}

void shcherbakov::Rectangle::move(const double dx, const double dy) noexcept
{
  pos_.x += dx;
  pos_.y += dy;
}

void shcherbakov::Rectangle::scale(const double k)
{
  if (!std::isfinite(k) || k <= 0)
  {
    throw std::invalid_argument("Wrong scale");
  }
  width_ *= k;
  height_ *= k;
}

shcherbakov::Shape * shcherbakov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
