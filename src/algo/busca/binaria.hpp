#include <cstddef>
#include <optional>
#include <vector>

namespace busca {
  template <typename T>
  std::optional<size_t> binaria(const std::vector<T>& arr, T x) {
      if (arr.empty()) return std::nullopt;

      size_t left = 0;
      size_t right = arr.size();

      while (left < right) {
        size_t mid = left + (right - left) / 2;

        if (arr[mid] == x) {
          return mid;
        }
        if (arr[mid] < x) {
          left = mid + 1;
        } else {
          right = mid;
        }
      }

      return std::nullopt;
  }
}
