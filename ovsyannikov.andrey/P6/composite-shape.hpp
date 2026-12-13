#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace ovsyannikov
{
  class CompositeShape
  {
  public:
    CompositeShape() = default;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;

    void preappend(std::unique_ptr< Shape > shape);
    void append(std::unique_ptr< Shape > shape);
    void add(std::size_t index, std::unique_ptr< Shape > shape);

    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    Shape & get(std::size_t index) noexcept;
    const Shape & get(std::size_t index) const noexcept;

    bool remove(std::size_t index) noexcept;
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t capacity);
    void shrink();
    std::size_t capacity() const noexcept;

    double getArea() const;
    rectangle_t getFrameRect() const;
    void scale(const point_t & pivot, double factor);

  private:
    using ShapePtr = std::unique_ptr< Shape >;
    using ShapeArray = std::unique_ptr< ShapePtr[] >;

    ShapeArray shapes_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void checkIndex(std::size_t index) const;
    void resizeStorage(std::size_t capacity);
  };
}

#endif
