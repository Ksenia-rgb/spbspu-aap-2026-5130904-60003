#include "composite-shape.hpp"

#include <stdexcept>
#include <algorithm>

namespace chacha
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    size_(other.size_),
    capacity_(other.capacity_)
  {
    shapes_ = capacity_ > 0 ? new Shape*[capacity_] : nullptr;
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      std::swap(shapes_, temp.shapes_);
      std::swap(size_, temp.size_);
      std::swap(capacity_, temp.capacity_);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::resize(size_t new_capacity)
  {
    if (new_capacity == 0)
    {
      clear();
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape** new_shapes = new Shape*[new_capacity];
    for (size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    if (!shape)
    {
      return;
    }
    if (size_ == capacity_)
    {
      resize(capacity_ == 0 ? 2 : capacity_ * 2);
    }
    for (size_t i = size_; i > 0; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[0] = shape->clone();
    ++size_;
  }

  void CompositeShape::append(Shape* shape)
  {
    if (!shape)
    {
      return;
    }
    if (size_ == capacity_)
    {
      resize(capacity_ == 0 ? 2 : capacity_ * 2);
    }
    shapes_[size_++] = shape->clone();
  }

  void CompositeShape::add(Shape* shape, size_t index)
  {
    if (!shape)
    {
      return;
    }
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }
    if (size_ == capacity_)
    {
      resize(capacity_ == 0 ? 2 : capacity_ * 2);
    }
    for (size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape->clone();
    ++size_;
  }

  Shape* CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return shapes_[0];
  }

  Shape* CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return shapes_[size_ - 1];
  }

  Shape* CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return shapes_[index];
  }

  Shape* CompositeShape::get(size_t index) const
  {
    if (index >= size_)
    {
      return nullptr;
    }
    return shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    delete shapes_[index];
    for (size_t i = index; i < size_ - 1; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    size_ = 0;
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }
  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  void CompositeShape::reserve(size_t new_capacity)
  {
    if (new_capacity > capacity_)
    {
      resize(new_capacity);
    }
  }

  void CompositeShape::shrink()
  {
    if (size_ < capacity_)
    {
      resize(size_);
    }
  }

  size_t CompositeShape::capacity() const
  {
    return capacity_;
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (size_t i = 0; i < size_; ++i)
    {
      total += shapes_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t first_rect = shapes_[0]->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width / 2.0;
    double max_x = first_rect.pos.x + first_rect.width / 2.0;
    double min_y = first_rect.pos.y - first_rect.height / 2.0;
    double max_y = first_rect.pos.y + first_rect.height / 2.0;

    for (size_t i = 1; i < size_; ++i)
    {
      rectangle_t curr = shapes_[i]->getFrameRect();
      min_x = std::min(min_x, curr.pos.x - curr.width / 2.0);
      max_x = std::max(max_x, curr.pos.x + curr.width / 2.0);
      min_y = std::min(min_y, curr.pos.y - curr.height / 2.0);
      max_y = std::max(max_y, curr.pos.y + curr.height / 2.0);
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::move(const point_t& new_pos)
  {
    rectangle_t frame = getFrameRect();
    move(new_pos.x - frame.pos.x, new_pos.y - frame.pos.y);
  }

  void CompositeShape::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Factor must be positive");
    }
    rectangle_t frame = getFrameRect();
    for (size_t i = 0; i < size_; ++i)
    {
      point_t shape_center = shapes_[i]->getFrameRect().pos;
      double dx = shape_center.x - frame.pos.x;
      double dy = shape_center.y - frame.pos.y;
      shapes_[i]->move(-dx, -dy);
      shapes_[i]->scale(factor);
      shapes_[i]->move(dx * factor, dy * factor);
    }
  }
}
