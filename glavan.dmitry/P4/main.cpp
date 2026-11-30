#include <iostream>
#include <cctype>
#include <cstddef>

namespace glavan {

  const int AlphabetSize = 26;

  int countDistinctLatin(const char *s) noexcept
  {
    if (s == nullptr) {
      return 0;
    }

    int seen[AlphabetSize] = {0};
    const char *p = s;
    while (*p != '\0') {
      const char c = *p;
      if (std::isalpha(static_cast< unsigned char >(c))) {
        const char low = static_cast< char >(std::tolower(static_cast< unsigned char >(c)));
        if (low >= 'a' && low <= 'z') {
          seen[low - 'a'] = 1;
        }
      }
      ++p;
    }

    int n = 0;
    int i = 0;
    while (i < AlphabetSize) {
      n += seen[i];
      ++i;
    }
    return n;
  }

  int appendDigits(const char *src, const char *second, char *dst, std::size_t dst_size) noexcept
  {
    if (src == nullptr || second == nullptr || dst == nullptr || dst_size == 0) {
      return -1;
    }

    std::size_t len = 0;
    const char *p = src;
    while (*p != '\0') {
      if (len + 1 >= dst_size) {
        return -1;
      }
      dst[len] = *p;
      ++len;
      ++p;
    }

    p = second;
    while (*p != '\0') {
      const char c = *p;
      if (std::isdigit(static_cast< unsigned char >(c))) {
        if (len + 1 >= dst_size) {
          return -1;
        }
        dst[len] = c;
        ++len;
      }
      ++p;
    }

    dst[len] = '\0';
    return static_cast< int >(len);
  }

  std::size_t countDigits(const char *s) noexcept
  {
    if (s == nullptr) {
      return 0;
    }
    std::size_t n = 0;
    const char *p = s;
    while (*p != '\0') {
      if (std::isdigit(static_cast< unsigned char >(*p))) {
        ++n;
      }
      ++p;
    }
    return n;
  }

}

char *readLine(std::size_t &outLen)
{
  std::size_t capacity = 16;
  std::size_t len = 0;
  char *buf = new char[capacity];

  int ch = 0;
  while ((ch = std::cin.get()) != EOF && ch != '\n') {
    if (len + 1 >= capacity) {
      capacity *= 2;

      char *newBuf = new char[capacity];
      for (std::size_t i = 0; i < len; ++i) {
        newBuf[i] = buf[i];
      }

      delete[] buf;
      buf = newBuf;
    }

    buf[len] = static_cast< char >(ch);
    ++len;
  }

  if (ch == EOF && len == 0) {
    delete[] buf;
    return nullptr;
  }

  buf[len] = '\0';
  outLen = len;
  return buf;
}

int main()
{
  std::size_t inputLen = 0;
  char *input = nullptr;
  char *buf = nullptr;

  try {
    input = readLine(inputLen);

    if (input == nullptr) {
      std::cerr << "Error";
      return 1;
    }

    const char *const second = "g1h2k";

    std::cout << glavan::countDistinctLatin(input) << '\n';

    const std::size_t needed = inputLen + glavan::countDigits(second) + 1;

    buf = new char[needed];

    if (glavan::appendDigits(input, second, buf, needed) < 0) {
      std::cerr << "Error";
      delete[] buf;
      delete[] input;
      return 1;
    }

    std::cout << buf << '\n';
  } catch (...) {
    delete[] buf;
    delete[] input;
    std::cerr << "Error";
    return 1;
  }

  delete[] buf;
  delete[] input;

  return 0;
}
