#include <iostream>
#include <cctype>
#include <cstddef>

namespace glavan {

  const int kAlphabetSize = 26;

  int countDistinctLatin(const char *s) noexcept
  {
    if (s == nullptr) {
      return -1;
    }

    int seen[kAlphabetSize] = {0};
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
    while (i < kAlphabetSize) {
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

char *readLine(std::size_t &out_len)
{
  constexpr std::size_t kInitialCapacity = 16;
  std::size_t capacity = kInitialCapacity;
  std::size_t len = 0;
  char *buf = new char[capacity];

  int ch = 0;
  while ((ch = std::cin.get()) != EOF && ch != '\n') {
    if (len + 1 >= capacity) {
      capacity *= 2;

      char *const new_buf = new char[capacity];
      for (std::size_t i = 0; i < len; ++i) {
        new_buf[i] = buf[i];
      }

      delete[] buf;
      buf = new_buf;
    }

    buf[len] = static_cast< char >(ch);
    ++len;
  }

  if (ch == EOF && len == 0) {
    delete[] buf;
    return nullptr;
  }

  buf[len] = '\0';
  out_len = len;
  return buf;
}

int main()
{
  std::size_t input_len = 0;
  char *input = nullptr;
  char *buf = nullptr;

  try {
    input = readLine(input_len);

    if (input == nullptr) {
      std::cerr << "Error";
      return 1;
    }

    const char *const second = "g1h2k";
    const int check_dis_latin = glavan::countDistinctLatin(input);
    if (check_dis_latin < 0) {
      std::cerr << "Error";
      delete[] input;
      return 1;
    }
    std::cout << glavan::countDistinctLatin(input) << '\n';

    const std::size_t needed = input_len + glavan::countDigits(second) + 1;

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
