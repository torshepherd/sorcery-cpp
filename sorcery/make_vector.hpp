#pragma once

#ifdef __cpp_lib_ranges_to_container
#include <ranges>
#endif
#include <iostream>
#include <memory>
#include <tuple>
#include <type_traits>
#include <vector>

// type trait for if a type is a tuple
template <typename T> struct is_tuple : std::false_type {};
template <typename... T> struct is_tuple<std::tuple<T...>> : std::true_type {};

template <typename T>
concept IsTuple = is_tuple<T>::value;

template <typename T, typename A = std::allocator<T>>
std::vector<T, A> make_vector(auto &&...args)
  requires((std::is_constructible_v<T, decltype(args)> ||
            (IsTuple<std::decay_t<
                 decltype(args)>>)/* && is constructible from tuple parts */) &&
           ...)
{
  std::vector<T, A> out;
  out.reserve(sizeof...(args));
  (
      [&] {
        if constexpr (std::is_constructible_v<T, decltype(args)>) {
          out.emplace_back(std::forward<decltype(args)>(args));
        } else if constexpr (IsTuple<std::decay_t<decltype(args)>>) {
          std::apply(
              [&](auto &&...inner_args) {
                out.emplace_back(
                    std::forward<decltype(inner_args)>(inner_args)...);
              },
              args);
        } else {
          []<bool _ = false> { static_assert(_, "Can't construct T"); }();
        }
      }(),
      ...);
  return out;
}

struct WarnsOnCopyMove {
  int i{};
  explicit WarnsOnCopyMove(int iIn) : i{iIn} {
    std::cout << "Constructor called with " << i << "\n";
  }
  WarnsOnCopyMove(int iIn, int j, int k) : i{iIn + j + k} {
    std::cout << "Other constructor called with " << i << "\n";
  }
  WarnsOnCopyMove(const WarnsOnCopyMove &) {
    std::cout << "Copy constructor called\n";
  }
  WarnsOnCopyMove(WarnsOnCopyMove &&) noexcept {
    std::cout << "Move constructor called\n";
  }
  WarnsOnCopyMove &operator=(const WarnsOnCopyMove &) {
    std::cout << "Copy assignment called\n";
    return *this;
  }
  WarnsOnCopyMove &operator=(WarnsOnCopyMove &&) noexcept {
    std::cout << "Move assignment called\n";
    return *this;
  }
  ~WarnsOnCopyMove() { std::cout << "Destructor called\n"; }
};

int main() {
  std::cout << "Init list:\n";

  {
    std::vector<WarnsOnCopyMove> v{WarnsOnCopyMove{1, 2, 3}, WarnsOnCopyMove{2},
                                   WarnsOnCopyMove{3}};
  }

#ifdef __cpp_lib_ranges_to_container
  std::cout << "\nranges::to\n";

  {
    auto v =
        std::views::iota(0, 3) |
        std::views::transform([](auto const v) { return WarnsOnCopyMove{v}; }) |
        std::ranges::to<std::vector<WarnsOnCopyMove>>();
  }
#endif

  std::cout << "\nmake_vector with rvalues\n";

  {
    auto v = make_vector<WarnsOnCopyMove>(
        WarnsOnCopyMove{1, 2, 3}, WarnsOnCopyMove{2}, WarnsOnCopyMove{3});
  }

  std::cout << "\nmake_vector with tuples of forwarded args\n";

  {
    auto v = make_vector<WarnsOnCopyMove>(std::forward_as_tuple(1, 2, 3),
                                          std::forward_as_tuple(2),
                                          std::forward_as_tuple(3));
  }

  std::cout
      << "\ninit list with make_vector inside with tuples of forwarded args\n";

  {
    auto v = std::vector<std::vector<WarnsOnCopyMove>>{
        make_vector<WarnsOnCopyMove>(std::forward_as_tuple(1, 2, 3),
                                     std::forward_as_tuple(2),
                                     std::forward_as_tuple(3)),
        make_vector<WarnsOnCopyMove>(std::forward_as_tuple(1, 2, 3),
                                     std::forward_as_tuple(2),
                                     std::forward_as_tuple(3))};
  }

  std::cout << "\nnested make_vector with tuples of forwarded args\n";

  {
    auto v = make_vector<std::vector<WarnsOnCopyMove>>(
        make_vector<WarnsOnCopyMove>(std::forward_as_tuple(1, 2, 3),
                                     std::forward_as_tuple(2),
                                     std::forward_as_tuple(3)),
        make_vector<WarnsOnCopyMove>(std::forward_as_tuple(1, 2, 3),
                                     std::forward_as_tuple(2),
                                     std::forward_as_tuple(3)));
  }
}
