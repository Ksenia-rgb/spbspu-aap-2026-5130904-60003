#include <iostream>
#include <limits>

namespace {
const int min_length = 3;
const int input_error = 1;
const int sequence_error = 2;
const long long max_ll = std::numeric_limits<long long>::max();
const long long min_ll = std::numeric_limits<long long>::min();
} // namespace

int main() {
  long long number = 0;
  long long prev = 0;
  long long prev_prev = 0;
  long long max_number = 0;
  long long after_max_count = 0;
  long long length = 0;
  long long sum_prev_count = 0;

  while (std::cin >> number) {
    if (number == 0) {
      break;
    }

    if (length == max_ll) {
      std::cerr << "Error: overflow\n";
      return input_error;
    }
    length++;

    if (length == 1) {
      max_number = number;
      after_max_count = 0;
    } else {
      if (number > max_number) {
        max_number = number;
        after_max_count = 0;
      } else {
        after_max_count++;
      }
    }

    if (length >= min_length) {
      if ((prev_prev > 0 && prev > max_ll - prev_prev) ||
          (prev_prev < 0 && prev < min_ll - prev_prev)) {
        std::cerr << "Error: overflow\n";
        return input_error;
      }

      if ((prev + prev_prev) == number) {
        sum_prev_count++;
      }
    }

    prev_prev = prev;
    prev = number;
  }

  if (!std::cin && !std::cin.eof()) {
    std::cerr << "Error: invalid input\n";
    return input_error;
  }

  bool has_error = false;
  if (length == 0) {
    std::cerr << "Error: short sequence\n";
    has_error = true;
  } else {
    std::cout << after_max_count << "\n";
  }

  if (length < min_length) {
    std::cerr << "Error: short sequence\n";
    has_error = true;
  } else {
    std::cout << sum_prev_count << "\n";
  }

  if (has_error) {
    return sequence_error;
  }

  return 0;
}
