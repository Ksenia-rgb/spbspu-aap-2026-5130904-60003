#include "composite-shape.hpp"
#include <stdexcept>
#include <algorithm>

namespace binkovsky
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
  }

  CompositeShape::CompositeShape(const CompositeShape & other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    shapes_ = new Shape *[other.size_];
    capacity_ = other.size_;

    try
    {
      for (size_t i = 0; i < other.size_; ++i)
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

  CompositeShape::CompositeShape(CompositeShape && other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape & CompositeShape::operator=(const CompositeShape & other)
  {
    if (this == &other)
    {
      return *this;
    }

    CompositeShape temp(other);
    *this = std::move(temp);
    return *this;
  }

  CompositeShape & CompositeShape::operator=(CompositeShape && other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return *this;
  }

  double CompositeShape::getArea() const
  {
    double area = 0.0;
    for (size_t i = 0; i < size_; ++i)
    {
      area += shapes_[i]->getArea();
    }
    return area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    rectangle_t frame = shapes_[0]->getFrameRect();
    double minX = frame.pos.x - frame.width / 2.0;
    double maxX = frame.pos.x + frame.width / 2.0;
    double minY = frame.pos.y - frame.height / 2.0;
    double maxY = frame.pos.y + frame.height / 2.0;

    for (size_t i = 1; i < size_; ++i)
    {
      frame = shapes_[i]->getFrameRect();
      minX = std::min(minX, frame.pos.x - frame.width / 2.0);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
      minY = std::min(minY, frame.pos.y - frame.height / 2.0);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
    }

    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void CompositeShape::move(const point_t & point)
  {
    const rectangle_t frame = getFrameRect();
    move(point.x - frame.pos.x, point.y - frame.pos.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("CompositeShape: scale coefficient must be positive");
    }

    const point_t center = getFrameRect().pos;

    for (size_t i = 0; i < size_; ++i)
    {
      point_t shapeCenter = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move(center.x - shapeCenter.x, center.y - shapeCenter.y);
      shapes_[i]->scale(coefficient);
      shapes_[i]->move((shapeCenter.x - center.x) * coefficient,
                       (shapeCenter.y - center.y) * coefficient);
    }
  }

  Shape * CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::resize(size_t newCapacity)
  {
    Shape ** newShapes = new Shape *[newCapacity];
    for (size_t i = 0; i < size_; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = newShapes;
    capacity_ = newCapacity;
  }

  void CompositeShape::append(const Shape * shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompositeShape: shape is nullptr");
    }

    if (size_ == capacity_)
    {
      resize(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    shapes_[size_] = shape->clone();
    ++size_;
  }

  void CompositeShape::preappend(const Shape * shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompositeShape: shape is nullptr");
    }

    if (size_ == capacity_)
    {
      resize(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    for (size_t i = size_; i > 0; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[0] = shape->clone();
    ++size_;
  }

  void CompositeShape::add(size_t index, const Shape * shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompositeShape: shape is nullptr");
    }
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape: index out of range");
    }

    if (size_ == capacity_)
    {
      resize(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    for (size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape->clone();
    ++size_;
  }

  Shape & CompositeShape::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape: empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape & CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape: empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape & CompositeShape::first()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape: empty");
    }
    return *shapes_[0];
  }

  const Shape & CompositeShape::first() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape: empty");
    }
    return *shapes_[0];
  }

  Shape & CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: index out of range");
    }
    return *shapes_[index];
  }

  const Shape & CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: index out of range");
    }
    return *shapes_[index];
  }

  Shape & CompositeShape::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape & CompositeShape::get(size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: index out of range");
    }

    delete shapes_[index];
    for (size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (size_ == 0)
    {
      return;
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0)
    {
      return;
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
}
