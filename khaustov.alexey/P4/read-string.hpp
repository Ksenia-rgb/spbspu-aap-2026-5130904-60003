#ifndef READ_STRING_HPP
#define READ_STRING_HPP

#include <cstddef>
#include <iosfwd>

namespace khaustov {
  char* readString(std::istream& in, size_t& length);
}

#endif
