#ifndef RING_HPP
#define RING_HPP

#include <memory>
#include <base-types.hpp>
#include <shape.hpp>

namespace ovsyannikov
{
  class Ring: public Shape
  {
  public:
    Ring(const point_t & pos, double inner_radius, double outer_radius);
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;

  protected:
    void scaleShape(double factor) override;

  private:
    point_t pos_;
    double inner_radius_;
    double outer_radius_;
  };
}

#endif
