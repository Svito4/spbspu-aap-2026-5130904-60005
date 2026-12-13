#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

shcherbakov::Diamond::Diamond(const point_t & pos, const double diag_x, const double diag_y):
  pos_(pos),
  diag_x_(diag_x),
  diag_y_(diag_y)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y) || !std::isfinite(diag_x_) || !std::isfinite(diag_y_))
  {
    throw std::invalid_argument("Wrong diamond");
  }
  if (diag_x_ <= 0 || diag_y_ <= 0)
  {
    throw std::invalid_argument("Wrong diagonals");
  }
}

double shcherbakov::Diamond::getArea() const noexcept
{
  return diag_x_ * diag_y_ / 2;
}

shcherbakov::rectangle_t shcherbakov::Diamond::getFrameRect() const noexcept
{
  return rectangle_t{diag_x_, diag_y_, pos_};
}

void shcherbakov::Diamond::move(const point_t & pos) noexcept
{
  pos_ = pos;
}

void shcherbakov::Diamond::move(const double dx, const double dy) noexcept
{
  pos_.x += dx;
  pos_.y += dy;
}

void shcherbakov::Diamond::scale(const double k)
{
  if (!std::isfinite(k) || k <= 0)
  {
    throw std::invalid_argument("Wrong scale");
  }
  diag_x_ *= k;
  diag_y_ *= k;
}

shcherbakov::Shape * shcherbakov::Diamond::clone() const
{
  return new Diamond(*this);
}
