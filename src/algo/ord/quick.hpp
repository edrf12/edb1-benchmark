#include <algorithm>
#include <utility>
#include <vector>

namespace ord {
  template <typename T>
  void quick_recursive(std::vector<T>& arr, int low, int high) {
    if (low < high) {
      // Particionamento (Lomuto)
      T pivot = arr[high];
      int i = low - 1;

      for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
          i++;
          std::swap(arr[i], arr[j]);
        }
      }
      std::swap(arr[i + 1], arr[high]);
      int pi = i + 1;

      // Chamadas recursivas
      quick_recursive(arr, low, pi - 1);
      quick_recursive(arr, pi + 1, high);
    }
  }

  template <typename T>
  void quick(std::vector<T>& arr) {
    if (!arr.empty()) {
      quick_recursive(arr, 0, static_cast<int>(arr.size()) - 1);
    }
  }
}
