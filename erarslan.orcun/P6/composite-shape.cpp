#include "composite-shape.hpp"
#include <stdexcept>

erarslan::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

erarslan::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0) {
    return;
  }
  Shape** const copies = new Shape*[other.size_];
  std::size_t created = 0;
  try {
    for (; created < other.size_; ++created) {
      copies[created] = other.shapes_[created]->clone();
    }
  } catch (...) {
    for (std::size_t i = 0; i < created; ++i) {
      delete copies[i];
    }
    delete[] copies;
    throw;
  }
  shapes_ = copies;
  size_ = other.size_;
}

erarslan::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

erarslan::CompositeShape::~CompositeShape()
{
  clear();
}

erarslan::CompositeShape& erarslan::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other) {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

erarslan::CompositeShape& erarslan::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other) {
    clear();
    swap(other);
  }
  return *this;
}

void erarslan::CompositeShape::preappend(const Shape& shape)
{
  add(shape, 0);
}

void erarslan::CompositeShape::append(const Shape& shape)
{
  add(shape, size_);
}

void erarslan::CompositeShape::add(const Shape& shape, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("composite shape: index out of range");
  }
  Shape** const extended = new Shape*[size_ + 1];
  Shape* copy = nullptr;
  try {
    copy = shape.clone();
  } catch (...) {
    delete[] extended;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i) {
    extended[i] = shapes_[i];
  }
  extended[index] = copy;
  for (std::size_t i = index; i < size_; ++i) {
    extended[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = extended;
  ++size_;
}

erarslan::Shape& erarslan::CompositeShape::first()
{
  return *shapes_[0];
}

const erarslan::Shape& erarslan::CompositeShape::first() const
{
  return *shapes_[0];
}

erarslan::Shape& erarslan::CompositeShape::last()
{
  return *shapes_[size_ - 1];
}

const erarslan::Shape& erarslan::CompositeShape::last() const
{
  return *shapes_[size_ - 1];
}

erarslan::Shape& erarslan::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const erarslan::Shape& erarslan::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

erarslan::Shape& erarslan::CompositeShape::at(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("composite shape: index out of range");
  }
  return *shapes_[index];
}

const erarslan::Shape& erarslan::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("composite shape: index out of range");
  }
  return *shapes_[index];
}

void erarslan::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("composite shape: index out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i) {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  if (size_ == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void erarslan::CompositeShape::dropFirst()
{
  remove(0);
}

void erarslan::CompositeShape::dropLast()
{
  if (size_ == 0) {
    throw std::out_of_range("composite shape: shape is empty");
  }
  remove(size_ - 1);
}

void erarslan::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t erarslan::CompositeShape::size() const noexcept
{
  return size_;
}

bool erarslan::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void erarslan::CompositeShape::swap(CompositeShape& other) noexcept
{
  Shape** const shapes = shapes_;
  shapes_ = other.shapes_;
  other.shapes_ = shapes;
  const std::size_t size = size_;
  size_ = other.size_;
  other.size_ = size;
}
