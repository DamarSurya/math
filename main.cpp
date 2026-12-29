#include "src/math.hpp"
#include "src/math/common.hpp"

#include "src/value_ptr.hpp"
#include "src/concepts.hpp"
#include "src/math/matrix_transform.hpp"

#include <iostream>
#include <print>

bool IsEqual(float a, float b,
             float epsilon = 1e-6f) noexcept {
  return std::abs(a - b) <=
         epsilon * std::max({1.0f, std::abs(a), std::abs(b)});
}
template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto Print(const math::matrix_t<T, Trows, Tcols>& mat) -> void;
template <typename T, std::size_t Tsize>
constexpr auto Print(const math::vector_t<T, Tsize>& vec) -> void;


auto main() -> int {
  std::println("Start.\n");

  

  std::println("\nEnd.");
  return 0;
}

template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto Print(const math::matrix_t<T, Trows, Tcols>& mat) -> void {

  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      std::print("{}, ", mat[i][j]);
    }
    std::print("\n");
  }
  std::print("\n");
}
template <typename T, std::size_t Tsize>
constexpr auto Print(const math::vector_t<T, Tsize>& vec) -> void {
  for (std::size_t i{}; i < Tsize; ++i) {
    std::print("{}, ", vec[i]);
  }
  std::print("\n");
}
