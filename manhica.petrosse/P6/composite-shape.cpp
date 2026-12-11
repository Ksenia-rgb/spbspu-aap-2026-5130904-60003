#include "composite-shape.hpp"

#include <stdexcept>

namespace manhica
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    shapes_ = new Shape *[other.size_]
    {
    };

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

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this == &other)
    {
      return *this;
    }

    CompositeShape temporary(other);

    Shape **const old_shapes = shapes_;
    const std::size_t old_size = size_;

    shapes_ = temporary.shapes_;
    size_ = temporary.size_;

    temporary.shapes_ = old_shapes;
    temporary.size_ = old_size;

    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    clear();

    shapes_ = other.shapes_;
    size_ = other.size_;

    other.shapes_ = nullptr;
    other.size_ = 0;

    return *this;
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid CompositeShape index");
    }

    Shape *const new_shape = shape.clone();

    Shape **new_shapes = nullptr;

    try
    {
      new_shapes = new Shape *[size_ + 1];

      for (std::size_t i = 0; i < index; ++i)
      {
        new_shapes[i] = shapes_[i];
      }

      new_shapes[index] = new_shape;

      for (std::size_t i = index; i < size_; ++i)
      {
        new_shapes[i + 1] = shapes_[i];
      }
    }
    catch (...)
    {
      delete new_shape;
      delete[] new_shapes;
      throw;
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid CompositeShape index");
    }

    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid CompositeShape index");
    }

    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid CompositeShape index");
    }

    Shape **new_shapes = nullptr;

    if (size_ > 1)
    {
      new_shapes = new Shape *[size_ - 1];

      for (std::size_t i = 0; i < index; ++i)
      {
        new_shapes[i] = shapes_[i];
      }

      for (std::size_t i = index + 1; i < size_; ++i)
      {
        new_shapes[i - 1] = shapes_[i];
      }
    }

    delete shapes_[index];
    delete[] shapes_;

    shapes_ = new_shapes;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }

    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
}
