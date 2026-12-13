#include "composite-shape.hpp"
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/shape-operations.hpp"

ovsyannikov::CompositeShape::CompositeShape(const CompositeShape & other)
{
  reserve(other.size_);
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    shapes_[i] = other.get(i).clone();
  }
  size_ = other.size_;
}

ovsyannikov::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(std::move(other.shapes_)),
  size_(std::exchange(other.size_, 0)),
  capacity_(std::exchange(other.capacity_, 0))
{}

ovsyannikov::CompositeShape & ovsyannikov::CompositeShape::operator=(const CompositeShape & other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    *this = std::move(copy);
  }
  return *this;
}

ovsyannikov::CompositeShape & ovsyannikov::CompositeShape::operator=(CompositeShape && other) noexcept
{
  if (this != &other)
  {
    shapes_ = std::move(other.shapes_);
    size_ = std::exchange(other.size_, 0);
    capacity_ = std::exchange(other.capacity_, 0);
  }
  return *this;
}

void ovsyannikov::CompositeShape::preappend(ShapePtr shape)
{
  add(0, std::move(shape));
}

void ovsyannikov::CompositeShape::append(ShapePtr shape)
{
  add(size_, std::move(shape));
}

void ovsyannikov::CompositeShape::add(std::size_t index, ShapePtr shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Shape insertion index is out of range");
  }

  if (!shape)
  {
    throw std::invalid_argument("Cannot add a null shape");
  }
  if (capacity_ == 0)
  {
    reserve(1);
  }
  else if (size_ == capacity_)
  {
    const std::size_t growth_factor = 2;
    reserve(capacity_ * growth_factor);
  }
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = std::move(shapes_[i - 1]);
  }
  shapes_[index] = std::move(shape);
  ++size_;
}

ovsyannikov::Shape & ovsyannikov::CompositeShape::first()
{
  return at(0);
}

const ovsyannikov::Shape & ovsyannikov::CompositeShape::first() const
{
  return at(0);
}

ovsyannikov::Shape & ovsyannikov::CompositeShape::last()
{
  checkIndex(0);
  return get(size_ - 1);
}

const ovsyannikov::Shape & ovsyannikov::CompositeShape::last() const
{
  checkIndex(0);
  return get(size_ - 1);
}

ovsyannikov::Shape & ovsyannikov::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const ovsyannikov::Shape & ovsyannikov::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

ovsyannikov::Shape & ovsyannikov::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const ovsyannikov::Shape & ovsyannikov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

bool ovsyannikov::CompositeShape::remove(std::size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = std::move(shapes_[i + 1]);
  }
  dropLast();
  return true;
}

void ovsyannikov::CompositeShape::dropFirst() noexcept
{
  remove(0);
}

void ovsyannikov::CompositeShape::dropLast() noexcept
{
  if (!empty())
  {
    --size_;
    shapes_[size_].reset();
  }
}

void ovsyannikov::CompositeShape::clear() noexcept
{
  while (!empty())
  {
    dropLast();
  }
}

std::size_t ovsyannikov::CompositeShape::size() const noexcept
{
  return size_;
}

bool ovsyannikov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void ovsyannikov::CompositeShape::reserve(std::size_t capacity)
{
  if (capacity > capacity_)
  {
    resizeStorage(capacity);
  }
}

void ovsyannikov::CompositeShape::shrink()
{
  if (capacity_ != size_)
  {
    resizeStorage(size_);
  }
}

std::size_t ovsyannikov::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

double ovsyannikov::CompositeShape::getArea() const
{
  double area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    area += get(i).getArea();
  }
  return area;
}

ovsyannikov::rectangle_t ovsyannikov::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return {};
  }

  FrameBounds bounds(first().getFrameRect());
  for (std::size_t i = 1; i < size_; ++i)
  {
    bounds.include(get(i).getFrameRect());
  }
  return bounds.getFrameRect();
}

void ovsyannikov::CompositeShape::scale(const point_t & pivot, double factor)
{
  if (!(factor > 0.0))
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  for (std::size_t i = 0; i < size_; ++i)
  {
    scaleFrom(get(i), pivot, factor);
  }
}

void ovsyannikov::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Shape index is out of range");
  }
}

void ovsyannikov::CompositeShape::resizeStorage(std::size_t capacity)
{
  ShapeArray storage{};
  if (capacity != 0)
  {
    storage = std::make_unique< ShapePtr[] >(capacity);
  }
  for (std::size_t i = 0; i < size_; ++i)
  {
    storage[i] = std::move(shapes_[i]);
  }
  shapes_ = std::move(storage);
  capacity_ = capacity;
}
