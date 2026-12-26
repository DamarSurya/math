#include "matrix_template.hpp"

#include <iostream>

bool IsEqual(float a, float b,
             float epsilon = 1e-6f) noexcept {
  return std::abs(a - b) <=
         epsilon * std::max({1.0f, std::abs(a), std::abs(b)});
}
template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto PrintMat(const gmath::matrix_t<T, Trows, Tcols>& mat) -> void;

namespace gmath {
using matrix4 = gmath::matrix_t<float, 4, 4>;
}
auto main() -> int {
  std::println("Start.\n");

  
  {
    using matrix = gmath::matrix_t<int, 4, 4>;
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

    PrintMat(a);
  }
  {
    using matrix = gmath::matrix_t<int, 2, 2>;
    matrix a(1, 2, 3, 4), b(1, 2, 3, 4);
    
    a*=b;
    PrintMat(a);
    a=b;
    a+=b;
    PrintMat(a);
    a=b;
    a-=b;
    PrintMat(a);

    a=b;
    a*=a;
    PrintMat(a); 
    a=b;
    a+=a;
    PrintMat(a); 
    a=b;
    a-=a;
    PrintMat(a);



  }

  std::println("\nEnd.");
  return 0;
}

template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto PrintMat(const gmath::matrix_t<T, Trows, Tcols>& mat) -> void {

  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      std::print("{}, ", mat[i][j]);
    }
    std::print("\n");
  }
  std::print("\n");
}
