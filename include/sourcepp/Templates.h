#pragma once

#include <concepts>
#include <type_traits>
#include <variant>

namespace sourcepp {

namespace detail {

template<typename T>
struct member_type;

template<typename C, typename T>
struct member_type<T C::*> { using type = T; };

} // namespace detail

template<typename T>
struct member_type : detail::member_type<std::remove_cvref_t<T>> {};

template<typename T>
using member_type_t = member_type<T>::type;

namespace detail {

template<typename T, typename V>
struct variant_holds;

template<typename T, typename... Ts>
struct variant_holds<T, std::variant<Ts...>> : std::bool_constant<(std::same_as<T, Ts> || ...)> {};

template<typename T, typename V>
constexpr auto variant_holds_v = variant_holds<T, V>::value;

} // namespace detail

template<typename T, typename V>
concept variant_holds = requires { requires detail::variant_holds_v<T, V>; };

} // namespace sourcepp
