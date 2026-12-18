#ifndef COMPOSITEFIG_HPP
#define COMPOSITEFIG_HPP
#include "../common/shape.hpp"
#include <cstddef>
namespace venediktov
{
  class CompFig
  {
  public:
    CompFig();
    ~CompFig();
    CompFig(const CompFig &other);
    CompFig &operator=(const CompFig &other);
    CompFig(CompFig &&other) noexcept;
    CompFig &operator=(CompFig &&other) noexcept;
    void preappend(Shape *fig);
    void append(Shape *fig);
    void add(Shape *fig, std::size_t ind);
    const Shape &first() const;
    Shape &first();
    const Shape &last() const;
    Shape &last();
    const Shape &at(std::size_t ind) const;
    Shape &at(std::size_t ind);
    const Shape &get(std::size_t ind) const noexcept;
    Shape &get(std::size_t ind) noexcept;
    void remove(std::size_t ind);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape **data_;
    std::size_t size_;
    void swap(CompFig &other) noexcept;
  };
}
#endif
