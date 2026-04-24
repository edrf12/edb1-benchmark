#include <optional>
#include <vector>

namespace busca {
  template <typename T>
  std::optional<size_t> sequencial(const std::vector<T>& arr, T x) {
    for (size_t i = 0; i < arr.size(); ++i) {
      if (arr[i] == x) {
        return i;
      }
    }
    return std::nullopt;
  }
}
