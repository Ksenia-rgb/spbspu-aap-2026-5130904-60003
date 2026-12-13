#ifndef SHAPE_VALIDATION_HPP
#define SHAPE_VALIDATION_HPP

#include <limits>
#include <stdexcept>

namespace ognovenko
{
  namespace detail
  {
    inline bool fitsDoubleRange(long double value)
    {
      const long double max_value = std::numeric_limits< double >::max();
      return value >= -max_value && value <= max_value;
    }

    inline double checkedToDouble(long double value, const char* const message)
    {
      if (!fitsDoubleRange(value))
      {
        throw std::overflow_error(message);
      }
      return static_cast< double >(value);
    }

    inline void validatePositive(double value, const char* const message)
    {
      const double max_value = std::numeric_limits< double >::max();
      if (!(value > 0.0) || value > max_value)
      {
        throw std::invalid_argument(message);
      }
    }

    inline double checkedPositiveProduct(double lhs, double rhs, const char* const message)
    {
      const double max_value = std::numeric_limits< double >::max();
      if (!(lhs > 0.0) || !(rhs > 0.0) || lhs > max_value / rhs)
      {
        throw std::overflow_error(message);
      }
      const double product = lhs * rhs;
      if (!(product > 0.0))
      {
        throw std::overflow_error(message);
      }
      return product;
    }

    inline double checkedPositiveSum(double lhs, double rhs, const char* const message)
    {
      const double max_value = std::numeric_limits< double >::max();
      if (!(lhs >= 0.0) || !(rhs >= 0.0) || lhs > max_value - rhs)
      {
        throw std::overflow_error(message);
      }
      return lhs + rhs;
    }

    inline double checkedAdd(double lhs, double rhs, const char* const message)
    {
      return checkedToDouble(static_cast< long double >(lhs) + rhs, message);
    }
  }
}

#endif
