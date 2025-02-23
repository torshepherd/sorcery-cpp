// #pragma once

#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>

auto make_dtor = [/* No captures, so sizeof/alignof == 1 */]<auto C = [] {}> {
  union dtor {
    ~dtor() { C(this); }
  };
  return dtor();
};
auto make_move_only =
    [/* No captures, so sizeof/alignof == 1 */]<auto C = [] {}> {
      union move_only {
        move_only() = default;
        move_only(const move_only &) = delete;
        move_only(move_only &&) noexcept { C(this); }
      };
      return move_only();
    };

template <typename T, typename... U>
concept is_all_same = (std::is_same_v<T, U> && ...);

// member fns

constexpr auto member_get = [] {};
// constexpr auto member_get = [] {};

template <typename T>
constexpr auto unique_ptr = [](auto *...ptr)
  requires((sizeof...(ptr) == 0 || sizeof...(ptr) == 1) &&
           (std::is_convertible_v<decltype(ptr), T *> && ...))
{
  return [data = (sizeof...(ptr) == 1 ? (ptr, ...) : static_cast<T *>(nullptr)),
          dtor = make_dtor.template operator()<[](auto *this_ptr) {
            // std::cout << "Cleaning up the data ptr with val: "
            //           << **(T **)(this_ptr - sizeof(T *)) << "\n";
            delete *(T **)(this_ptr - sizeof(T *));
          }>(),
          move_only = make_move_only.template operator()<[](auto *this_ptr) {
            std::cout << "Moving from data ptr with val: "
                      << **(T **)(this_ptr - sizeof(T *)) << "\n";
            *(T **)(this_ptr - sizeof(T *)) = nullptr;
          }>()]() {
    // if constexpr (std::is_same_v<decltype(arg), decltype(member_get)>) {
    return data;
    // }
  };
};

// template <typename T>
// decltype(auto) operator*(const decltype(unique_ptr<T>()) &in) {
//   return in()
// }

// template <typename T>
// decltype(auto) operator bool(const decltype(unique_ptr<T>()) &in) {
//   return in(operator_bool);
// }

// int main() {
//   auto v = unique_ptr<int>(new int(42));
//   std::cout << "v: " << *v();
//   // auto *raw = v(member_get());
//   // auto v2 = std::move(v);
// }

// vector with no classes/structs?

auto make_smfs = []<auto C = [] {}> {
  union $ {
    // No copy or move
    $(const $ &) = delete;
    $ &operator=(const $ &) = delete;
    $($ &&) noexcept = delete;
    $ &operator=($ &&) = delete;
    // default-constructible and callback on dtor
    $() = default;
    ~$() { C(this); }
  };
  return $();
};

namespace ctors {
template <typename... Args>
concept default_ = sizeof...(Args) == 0;
template <typename... Args>
concept count = sizeof...(Args) == 1 && (std::is_same_v<Args, size_t>, ...);

template <typename T> struct is_initializer_list : std::false_type {};
template <typename T>
struct is_initializer_list<std::initializer_list<T>> : std::true_type {};

template <typename... Args>
concept init_list =
    sizeof...(Args) == 1 && (is_initializer_list<Args>::value, ...);

}; // namespace ctors

namespace fn {
constexpr auto at = [] {};
constexpr auto size = [] {};
constexpr auto begin = [] {};
constexpr auto end = [] {};
constexpr auto emplace_back = [] {};
constexpr auto push_back = [] {};
constexpr auto reserve = [] {};
} // namespace fn

template <typename T>
constexpr auto vector = [](auto &&...ctor_args)
  requires(ctors::default_<decltype(ctor_args)...> ||
           ctors::init_list<decltype(ctor_args)...>)
{
  return [data = static_cast<T *>(nullptr), size = 0UZ, cap = 0UZ,
          //
          smfs = make_smfs.template operator()<[](auto *this_ptr) {
            delete *(T **)(this_ptr - sizeof(T *));
          }>()](auto tag, auto &&...args) {
    if constexpr (std::is_same_v<decltype(tag), decltype(member_get)>) {
      return data;
    }
  };
};

int main() {
  auto v = unique_ptr<int>(new int(42));
  std::cout << "v: " << *v();
  // auto *raw = v(member_get());
  // auto v2 = std::move(v);
}