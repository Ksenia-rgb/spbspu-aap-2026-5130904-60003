#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace boretskii
{
  class CompositeShape : public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    double getArea() const override;
    Shape* clone() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

    void append(Shape* shape);
    void preappend(Shape* shape);
    void add(Shape* shape, size_t index);

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& get(size_t index);
    const Shape& get(size_t index) const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    size_t size() const;
    bool empty() const;
    void reserve(size_t new_capacity);
    void shrink();
    size_t capacity() const;

  private:
    Shape** shapes_;
    size_t size_;
    size_t capacity_;
  };
}

#endif
