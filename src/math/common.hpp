#pragma once
#include "../types/vector3.hpp"
#include "../types/vector_template.hpp"

#include <type_traits>

namespace math {
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto radians(T degree_unit) noexcept -> T;
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto degrees(T radian_unit) noexcept -> T;

template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto sin(T angle) noexcept -> T;
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto cos(T angle) noexcept -> T;
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto tan(T angle) noexcept -> T;

template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto arcsin(T angle) noexcept -> T;
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto arccos(T angle) noexcept -> T;
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
constexpr auto arctan(T angle) noexcept -> T;

template <typename T>
constexpr auto clamp(T val, T min_val, T max_val) noexcept -> T;


template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
constexpr auto length(const vector_t<T, Tsize>& vec) noexcept -> ResultT;
template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
constexpr auto magnitude(const vector_t<T, Tsize>& vec) noexcept -> ResultT;
template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
constexpr auto normalize(const vector_t<T, Tsize>& vec) noexcept -> vector_t<ResultT, Tsize>;

template <typename T, std::size_t Tsize>
constexpr auto distance(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>;
template <typename T, std::size_t Tsize>
constexpr auto dot(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> T;
constexpr auto cross(const vector3& lhs, const vector3& rhs) noexcept -> vector3;
template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
constexpr auto angle(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> ResultT;



} // namespace math
#include "common.inl"
