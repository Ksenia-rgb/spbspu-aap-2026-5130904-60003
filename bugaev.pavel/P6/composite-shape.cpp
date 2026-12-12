#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

bugaev::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

bugaev::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }

  shapes_ = new Shape *[other.size_];

  try
  {
    for (; size_ < other.size_; ++size_)
    {
      shapes_[size_] = other.shapes_[size_]->clone();
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

bugaev::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

bugaev::CompositeShape::~CompositeShape()
{
  clear();
}

bugaev::CompositeShape &bugaev::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }

  return *this;
}

bugaev::CompositeShape &bugaev::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }

  return *this;
}

void bugaev::CompositeShape::append(const Shape &shape)
{
  add(shape, size_);
}

void bugaev::CompositeShape::preappend(const Shape &shape)
{
  add(shape, 0);
}

void bugaev::CompositeShape::add(const Shape &shape, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  Shape *const new_shape = shape.clone();
  Shape **new_shapes = nullptr;

  try
  {
    new_shapes = new Shape *[size_ + 1];
  }
  catch (...)
  {
    delete new_shape;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }

  new_shapes[index] = new_shape;

  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

bugaev::Shape &bugaev::CompositeShape::first()
{
  return at(0);
}

const bugaev::Shape &bugaev::CompositeShape::first() const
{
  return at(0);
}

bugaev::Shape &bugaev::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }

  return at(size_ - 1);
}

const bugaev::Shape &bugaev::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }

  return at(size_ - 1);
}

bugaev::Shape &bugaev::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  return *shapes_[index];
}

const bugaev::Shape &bugaev::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  return *shapes_[index];
}

bugaev::Shape &bugaev::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const bugaev::Shape &bugaev::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void bugaev::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  delete shapes_[index];

  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }

  --size_;

  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void bugaev::CompositeShape::dropFirst()
{
  remove(0);
}

void bugaev::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }

  remove(size_ - 1);
}

void bugaev::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }

  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t bugaev::CompositeShape::size() const
{
  return size_;
}

bool bugaev::CompositeShape::empty() const
{
  return size_ == 0;
}

void bugaev::CompositeShape::swap(CompositeShape &other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

