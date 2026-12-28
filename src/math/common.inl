#include "common.hpp"
#include <cmath>
#include <limits>
#include <algorithm>

namespace math {

template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto radians(T degree_unit) noexcept -> T {
  return degree_unit * static_cast<T>(M_PI) / static_cast<T>(180);
}
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto degrees(T radian_unit) noexcept -> T {
  return radian_unit * static_cast<T>(180) / static_cast<T>(M_PI);
}


template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto sin(T angle) noexcept -> T {
  T res = std::sin(angle);
  if (std::abs(res) < std::numeric_limits<T>::epsilon()) 
    return static_cast<T>(0);
  return res;
}
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto cos(T angle) noexcept -> T {
  T res = std::cos(angle);
  if (std::abs(res) < std::numeric_limits<T>::epsilon()) 
    return static_cast<T>(0);
  return res;
}
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto tan(T angle) noexcept -> T {
  T res = std::tan(angle);
  if (std::abs(res) < std::numeric_limits<T>::epsilon()) 
    return static_cast<T>(0);
  return res;
}

template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto arcsin(T angle) noexcept -> T {
  T res = std::asin(angle);
  if (std::abs(res) < std::numeric_limits<T>::epsilon()) 
    return static_cast<T>(0);
  return res;
}
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto arccos(T angle) noexcept -> T {
  T res = std::acos(angle);
  if (std::abs(res) < std::numeric_limits<T>::epsilon()) 
    return static_cast<T>(0);
  return res;
}
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> >
constexpr auto arctan(T angle) noexcept -> T {
  T res = std::atan(angle);
  if (std::abs(res) < std::numeric_limits<T>::epsilon()) 
    return static_cast<T>(0);
  return res;
}

template <typename T>
constexpr auto clamp(T val, T min_val, T max_val) noexcept -> T {
  return (val <= min_val) ? min_val : (val >= max_val) ? max_val: val;
}


template <typename T, std::size_t Tsize, typename ResultT>
constexpr auto length(const vector_t<T, Tsize>& vec) noexcept -> ResultT {
  ResultT sum{};
  for (std::size_t i{}; i < Tsize; ++i) {
    sum += vec[i] * vec[i];
  }
  return std::sqrt(sum);
}
template <typename T, std::size_t Tsize, typename ResultT>
constexpr auto magnitude(const vector_t<T, Tsize>& vec) noexcept -> ResultT {
  ResultT sum{};
  for (std::size_t i{}; i < Tsize; ++i) {
    sum += vec[i] * vec[i];
  }
  return std::sqrt(sum);
}
template <typename T, std::size_t Tsize, typename ResultT>
constexpr auto normalize(const vector_t<T, Tsize>& vec) noexcept -> vector_t<ResultT, Tsize> {
  ResultT len = length(vec);
  if (len == static_cast<ResultT>(0)) {
    return vector_t<ResultT, Tsize>();
  }
  return vec / len;
}

template <typename T, std::size_t Tsize> 
constexpr auto distance(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>{
  return lhs - rhs;
}
template <typename T, std::size_t Tsize>
constexpr auto dot(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> T {
  T sum{};
  for (std::size_t i{}; i < Tsize; ++i) {
    sum += lhs[i] * rhs[i];
  }
  return sum;
}
constexpr auto cross(const vector3& lhs, const vector3& rhs) noexcept -> vector3 {
  return vector3(
      lhs.y * rhs.z - lhs.z * rhs.y,
      lhs.z * rhs.x - lhs.x * rhs.z,
      lhs.x * rhs.y - lhs.y * rhs.x
      );
}

template <typename T, std::size_t Tsize, typename ResultT>
constexpr auto angle(const vector_t<T, Tsize>& a, const vector_t<T, Tsize>& b) noexcept -> ResultT {
  ResultT mag = magnitude(a) * magnitude(b);
  if (mag == static_cast<ResultT>(0)) return ResultT{};
  ResultT theta = static_cast<ResultT>(dot(a, b)) / mag;

  return std::acos(std::clamp(theta, static_cast<ResultT>(-1), static_cast<ResultT>(1)));
}

} // namespace math
