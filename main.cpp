#include "src/types/matrix_template.hpp"
#include "src/types/vector_template.hpp"

#include <iostream>
#include <print>

#include "src/math.hpp"

bool IsEqual(float a, float b,
             float epsilon = 1e-6f) noexcept {
  return std::abs(a - b) <=
         epsilon * std::max({1.0f, std::abs(a), std::abs(b)});
}
template <typename T, std::size_t Trows, std::size_t Tcols>
  requires std::is_integral_v<T>
constexpr auto IsEqual(const math::matrix_t<T, Trows, Tcols>& a, const math::matrix_t<T, Trows, Tcols>& b) -> bool;
template <typename T, std::size_t Tsize>
  requires std::is_integral_v<T>
constexpr auto IsEqual(const math::vector_t<T, Tsize>& a, const math::vector_t<T, Tsize>& b) -> bool;

template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto Print(const math::matrix_t<T, Trows, Tcols>& mat) -> void;
template <typename T, std::size_t Tsize>
constexpr auto Print(const math::vector_t<T, Tsize>& mat) -> void;

auto main() -> int {
  std::println("Start.\n");

  {
    using matrix = math::imatrix4;
    constexpr auto a = matrix(2, 0, 0, 0,
                              0, 2, 0, 0,
                              0, 0, 2, 0,
                              0, 0, 0, 2);
    static_assert(a[2][2] == 2);
    static_assert(a.at(2, 2) == 2);
    static_assert((a * 2)[2][2] == 4);
    static_assert((a / 2)[2][2] == 1);
    static_assert((2 * a)[2][2] == 4);
    static_assert((2 / a)[2][2] == 1);

    auto b = matrix(1);
    b *= 2;
    assert(b[1][1] == 2);
    b /= 2;
    assert(b[1][1] == 1);

    Print(a);
  }
  {
    using matrix = math::matrix_t<int, 2, 2>;
    matrix a(1, 2, 3, 4), b(1, 2, 3, 4);
    a.swap(b);
    a *= b;
    assert(IsEqual(a, matrix(7, 10, 15, 22)));
    a = b;
    a += b;
    assert(IsEqual(a, matrix(2, 4, 6, 8)));
    a = b;
    a -= b;
    assert(IsEqual(a, matrix(0)));

    a = b;
    a *= a;
    assert(IsEqual(a, matrix(7, 10, 15, 22)));
  }
  {
    using vector = math::vector_t<int, 3>;
    constexpr auto a = vector(2);
    constexpr auto b = vector(2, 2, 2);

    static_assert(a.at(0) == 2);
    static_assert(a[0] == 2);
    static_assert((a * 2)[0] == 4);
    static_assert((a / 2)[0] == 1);
    static_assert((2 * a)[0] == 4);
    static_assert((2 / a)[0] == 1);

    static_assert((a * b)[0] == 4);
    static_assert((a / b)[0] == 1);
    static_assert((a + b)[0] == 4);
    static_assert((a - b)[0] == 0);
  }
  {
    using vector = math::vector_t<int, 3>;
    auto a = vector(2);
    auto b = vector(2, 2, 2);

    a *= b;
    assert(IsEqual(a, vector(4)));
    a = b;
    a /= b;
    assert(IsEqual(a, vector(1)));
    a = b;
    a += b;
    assert(IsEqual(a, vector(4)));
    a = b;
    a -= b;
    assert(IsEqual(a, vector(0)));
    a = b;
    a *= 2;
    assert(IsEqual(a, vector(4)));
    a = b;
    a /= 2;
    assert(IsEqual(a, vector(1)));
  }

  std::println("\nEnd.");
  return 0;
}

template <typename T, std::size_t Trows, std::size_t Tcols>
  requires std::is_integral_v<T>
constexpr auto IsEqual(const math::matrix_t<T, Trows, Tcols>& a, const math::matrix_t<T, Trows, Tcols>& b) -> bool {
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      if (a[i][j] != b[i][j])
        return false;
    }
  }
  return true;
}
template <typename T, std::size_t Tsize>
  requires std::is_integral_v<T>
constexpr auto IsEqual(const math::vector_t<T, Tsize>& a, const math::vector_t<T, Tsize>& b) -> bool {
  for (std::size_t i{}; i < Tsize; ++i) {
    if (a[i] != b[i])
      return false;
  }
  return true;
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
