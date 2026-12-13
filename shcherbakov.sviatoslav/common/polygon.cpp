#include "polygon.hpp"

#include <cmath>
#include <stdexcept>

shcherbakov::Polygon::Polygon(const Polygon & other):
  points_(other.count_ > 0 ? new point_t[other.count_] : nullptr),
  count_(other.count_)
{
  for (std::size_t i = 0; i < count_; ++i)
  {
    points_[i] = other.points_[i];
  }
}

shcherbakov::Polygon::Polygon(Polygon && other) noexcept:
  points_(other.points_),
  count_(other.count_)
{
  other.points_ = nullptr;
  other.count_ = 0;
}

shcherbakov::Polygon::Polygon(const point_t * const points, const std::size_t count):
  points_(nullptr),
  count_(0)
{
  if (points == nullptr || count < 3)
  {
    throw std::invalid_argument("Too few points");
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    if (!std::isfinite(points[i].x) || !std::isfinite(points[i].y))
    {
      throw std::invalid_argument("Bad point");
    }
  }
  const double area = doubledArea(points, count);
  if (!std::isfinite(area) || area == 0)
  {
    throw std::invalid_argument("Wrong area");
  }

  points_ = new point_t[count];
  count_ = count;
  for (std::size_t i = 0; i < count_; ++i)
  {
    points_[i] = points[i];
  }
}

shcherbakov::Polygon::~Polygon()
{
  delete[] points_;
}

shcherbakov::Polygon & shcherbakov::Polygon::operator=(const Polygon & other)
{
  if (this == &other)
  {
    return *this;
  }
  point_t * const new_points = other.count_ > 0 ? new point_t[other.count_] : nullptr;
  for (std::size_t i = 0; i < other.count_; ++i)
  {
    new_points[i] = other.points_[i];
  }
  delete[] points_;
  points_ = new_points;
  count_ = other.count_;
  return *this;
}

shcherbakov::Polygon & shcherbakov::Polygon::operator=(Polygon && other) noexcept
{
  if (this != &other)
  {
    delete[] points_;
    points_ = other.points_;
    count_ = other.count_;
    other.points_ = nullptr;
    other.count_ = 0;
  }
  return *this;
}

double shcherbakov::Polygon::getArea() const noexcept
{
  return std::abs(doubledArea(points_, count_)) / 2;
}

shcherbakov::rectangle_t shcherbakov::Polygon::getFrameRect() const noexcept
{
  if (count_ == 0)
  {
    return rectangle_t{0, 0, point_t{0, 0}};
  }
  double min_x = points_[0].x;
  double max_x = points_[0].x;
  double min_y = points_[0].y;
  double max_y = points_[0].y;
  for (std::size_t i = 1; i < count_; ++i)
  {
    if (points_[i].x < min_x)
    {
      min_x = points_[i].x;
    }
    if (points_[i].x > max_x)
    {
      max_x = points_[i].x;
    }
    if (points_[i].y < min_y)
    {
      min_y = points_[i].y;
    }
    if (points_[i].y > max_y)
    {
      max_y = points_[i].y;
    }
  }
  const point_t mid{(min_x + max_x) / 2, (min_y + max_y) / 2};
  return rectangle_t{max_x - min_x, max_y - min_y, mid};
}

void shcherbakov::Polygon::move(const point_t & pos) noexcept
{
  if (count_ == 0)
  {
    return;
  }
  const point_t cur = center();
  move(pos.x - cur.x, pos.y - cur.y);
}

void shcherbakov::Polygon::move(const double dx, const double dy) noexcept
{
  for (std::size_t i = 0; i < count_; ++i)
  {
    points_[i].x += dx;
    points_[i].y += dy;
  }
}

void shcherbakov::Polygon::scale(const double k)
{
  if (!std::isfinite(k) || k <= 0)
  {
    throw std::invalid_argument("Wrong scale");
  }
  if (count_ == 0)
  {
    return;
  }
  const point_t cur = center();
  for (std::size_t i = 0; i < count_; ++i)
  {
    points_[i].x = cur.x + (points_[i].x - cur.x) * k;
    points_[i].y = cur.y + (points_[i].y - cur.y) * k;
  }
}

shcherbakov::Shape * shcherbakov::Polygon::clone() const
{
  return new Polygon(*this);
}

double shcherbakov::Polygon::doubledArea(const point_t * const points, const std::size_t count) noexcept
{
  if (count < 3)
  {
    return 0;
  }
  const point_t first = points[0];
  double sum = 0;
  for (std::size_t i = 1; i + 1 < count; ++i)
  {
    const point_t a{points[i].x - first.x, points[i].y - first.y};
    const point_t b{points[i + 1].x - first.x, points[i + 1].y - first.y};
    sum += a.x * b.y - b.x * a.y;
  }
  return sum;
}

shcherbakov::point_t shcherbakov::Polygon::center() const noexcept
{
  const double doubled_area = doubledArea(points_, count_);
  if (doubled_area == 0)
  {
    return point_t{0, 0};
  }
  const point_t first = points_[0];
  double cx = 0;
  double cy = 0;
  for (std::size_t i = 1; i + 1 < count_; ++i)
  {
    const point_t a{points_[i].x - first.x, points_[i].y - first.y};
    const point_t b{points_[i + 1].x - first.x, points_[i + 1].y - first.y};
    const double part = a.x * b.y - b.x * a.y;
    cx += (a.x + b.x) * part;
    cy += (a.y + b.y) * part;
  }
  return point_t{first.x + cx / (3 * doubled_area), first.y + cy / (3 * doubled_area)};
}
