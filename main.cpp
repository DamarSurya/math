#include "src/math.hpp"
#include "src/math/common.hpp"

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

  
  {
    using matrix = math::matrix_t<int, 4, 4>;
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
    
    a*=b;
    Print(a);
    a=b;
    a+=b;
    Print(a);
    a=b;
    a-=b;
    Print(a);

    a=b;
    a*=a;
    Print(a); 
    a=b;
    a+=a;
    Print(a); 
    a=b;
    a-=a;
    Print(a);

  }

  {
    math::vector3 a(1), b(2);

    std::println("{}", math::length(a));
    Print(math::cross(b, math::vector3(1, 3, 1)));
    std::println("{}", math::length(math::ivector3(1)));
    std::println("{}", math::angle(a, math::vector3(1, 3, 1)));

    Print(math::normalize(b));

    std::println("{}, {}", math::cos(math::radians(90.0)), std::cos(math::radians(90.0)));
  }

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
