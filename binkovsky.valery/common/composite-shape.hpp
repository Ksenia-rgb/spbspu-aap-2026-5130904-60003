#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "shape.hpp"
#include <cstddef>

namespace binkovsky
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape() override;

    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t & point) override;
    void move(double dx, double dy) override;

    void scale(double coefficient) override;

    Shape * clone() const override;

    void append(const Shape * shape);
    void preappend(const Shape * shape);
    void add(size_t index, const Shape * shape);

    Shape & last();
    const Shape & last() const;
    Shape & first();
    const Shape & first() const;

    Shape & at(size_t index);
    const Shape & at(size_t index) const;
    Shape & get(size_t index);
    const Shape & get(size_t index) const;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    size_t size() const;
    bool empty() const;

  private:
    Shape ** shapes_;
    size_t size_;
    size_t capacity_;

    void resize(size_t newCapacity);
  };
}

#endif
