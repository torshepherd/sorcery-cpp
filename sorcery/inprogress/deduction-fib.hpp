#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <string_view>
#include <type_traits>

// value_as_type

template <auto expr> struct value_as_type {
  using type_of_value = decltype(expr);
  static constexpr auto result = expr;
  constexpr operator type_of_value() { return expr; }
  constexpr value_as_type() = default;
  //   constexpr value_as_type(type_of_value) {}
};

// template <typename T> value_as_type(T p) -> value_as_type<p>;
static_assert(3 == value_as_type<3>{}.result);

template <typename> struct is_value_as_type_t : std::false_type {};

template <auto expr>
struct is_value_as_type_t<value_as_type<expr>> : std::true_type {};

template <typename T>
concept value_as_typelike = is_value_as_type_t<T>::value;

static_assert(value_as_typelike<value_as_type<3>>);

// fib

template <value_as_typelike T> struct fib_type {
  constexpr fib_type(auto) {};
  constexpr operator auto() { return T::result; }
};

template <typename T>
fib_type(T)
    -> fib_type<value_as_type<
        static_cast<int>(
            std::conditional_t<T::result == 1, value_as_type<1>,
                               fib_type<value_as_type<T::result - 1>>>{}) +
        static_cast<int>(
            std::conditional_t<T::result == 2, value_as_type<2>,
                               fib_type<value_as_type<T::result - 2>>>{})>>;

static_assert(fib_type(value_as_type<43>{}) == 44);

// And now for something different

template <size_t Footprint> struct cxstring {
  char data[Footprint];
  constexpr size_t size() const { return Footprint - 1; }
  constexpr cxstring(const char (&init)[Footprint]) {
    std::copy_n(init, Footprint, data);
  }
};

template <auto str> struct type_string {
  using type_string_tag = void;
  static constexpr const char *data() { return str.data; }
  static constexpr size_t size() { return str.size(); }
  static constexpr std::string_view view() {
    return std::string_view{data(), size()};
  }
};

template <
    cxstring str /*static `template parameter object` for each unique value*/>
constexpr auto operator"" _t() {
  return type_string<str>{};
}

int main() {
  static_assert(std::same_as<decltype("123"_t), decltype("123"_t)>);
  static_assert(not std::same_as<decltype("123"_t), decltype("456"_t)>);
  {
    constexpr auto a = "hello"_t;
    constexpr auto b = "hello"_t;
    static_assert(a.view() == b.view());
    constexpr auto c = a.view()[0];
  }
  {
    constexpr auto a = "hello"_t;
    constexpr auto b = "goodbye"_t;
    static_assert(a.view() != b.view());
  }
}