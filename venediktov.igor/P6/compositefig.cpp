#include "compositefig.hpp"
#include "../common/shape.hpp"
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace venediktov
{
  CompFig::CompFig():
    data_(nullptr),
    size_(0)
  {}
  CompFig::~CompFig()
  {
    clear();
  }
  void CompFig::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
  }
  CompFig::CompFig(const CompFig &other):
    data_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }
    try
    {
      data_ = new Shape *[other.size_];
      for (std::size_t i = 0; i < other.size_; i++)
      {
        data_[i] = other.data_[i]->clone();
        size_++;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }
  void CompFig::swap(CompFig &other) noexcept
  {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
  }
  CompFig &CompFig::operator=(const CompFig &other)
  {
    if (this == &other)
    {
      return *this;
    }
    CompFig temp = other;
    swap(temp);
    return *this;
  }
  CompFig::CompFig(CompFig &&other) noexcept:
    data_(nullptr),
    size_(0)
  {
    swap(other);
  }

  CompFig &CompFig::operator=(CompFig &&other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    clear();
    swap(other);
    return *this;
  }

  void CompFig::add(Shape *fig, std::size_t ind)
  {
    if (fig == nullptr)
    {
      throw std::invalid_argument("Figure is nullptr");
    }
    if (ind > size_)
    {
      throw std::out_of_range("Index is more than array's length");
    }
    const std::size_t size_new = size_ + 1;
    Shape **const temp = new Shape *[size_new];
    for (std::size_t i = 0; i < size_new; i++)
    {
      if (i < ind)
      {
        temp[i] = data_[i];
      }
      else if (i == ind)
      {
        temp[i] = fig;
      }
      else
      {
        temp[i] = data_[i - 1];
      }
    }
    delete[] data_;
    size_ = size_new;
    data_ = temp;
  }
  void CompFig::preappend(Shape *fig)
  {
    add(fig, 0);
  }
  void CompFig::append(Shape *fig)
  {
    add(fig, size_);
  }

  const Shape &CompFig::first() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Array is empty");
    }
    return *data_[0];
  }
  Shape &CompFig::first()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Array is empty");
    }
    return *data_[0];
  }
  const Shape &CompFig::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Array is empty");
    }
    return *data_[size_ - 1];
  }
  Shape &CompFig::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Array is empty");
    }
    return *data_[size_ - 1];
  }
  const Shape &CompFig::at(std::size_t ind) const
  {
    if (ind >= size_)
    {
      throw std::out_of_range("Index is more than size of the array");
    }
    return *data_[ind];
  }
  Shape &CompFig::at(std::size_t ind)
  {
    if (ind >= size_)
    {
      throw std::out_of_range("Index is more than size of the array");
    }
    return *data_[ind];
  }
  const Shape &CompFig::get(std::size_t ind) const noexcept
  {
    return *data_[ind];
  }
  Shape &CompFig::get(std::size_t ind) noexcept
  {
    return *data_[ind];
  }
  void CompFig::remove(std::size_t ind)
  {
    if (ind >= size_)
    {
      throw std::out_of_range("Index is more than size of the array");
    }
    if (size_ == 1)
    {
      clear();
      return;
    }
    Shape **const temp = new Shape *[size_ - 1];
    for (std::size_t i = 0; i < ind; i++)
    {
      temp[i] = data_[i];
    }
    for (std::size_t i = ind; i < size_ - 1; i++)
    {
      temp[i] = data_[i + 1];
    }
    delete data_[ind];
    delete[] data_;
    data_ = temp;
    size_ -= 1;
  }
  void CompFig::dropFirst()
  {
    remove(0);
  }
  void CompFig::dropLast()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Index is more than size of the array");
    }
    remove(size_ - 1);
  }
  std::size_t CompFig::size() const noexcept
  {
    return size_;
  }
  bool CompFig::empty() const noexcept
  {
    if (size_ > 0)
    {
      return false;
    }
    return true;
  }
}
