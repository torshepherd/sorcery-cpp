#pragma once

#include <cassert>
#include <coroutine>
#include <map>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <type_traits>

template <typename... T>
concept AtLeastOneArgument = sizeof...(T) > 0;

struct suspend_if {
  bool should_suspend;
  [[nodiscard]] bool await_ready() const noexcept {
    //                          : "does not have value, should not suspend");
    return !should_suspend;
  }
  void await_suspend(std::coroutine_handle<>) const noexcept {}
  void await_resume() const noexcept {}
};

template <typename ReturnType, typename... Args>
struct static_cached_promise_type;

template <typename ReturnType> struct static_cache {
  template <typename... Args>
  using promise_type = static_cached_promise_type<ReturnType, Args...>;

  std::optional<ReturnType> *return_handle_;

  [[nodiscard]] auto get() const -> const ReturnType & {
    if (return_handle_) {
      return return_handle_->value();
    }
    throw std::runtime_error("Return handle is null");
  }
  operator ReturnType() && { return std::move(return_handle_->value()); }
};

// this is not thread safe, it's basically a global, this is ungood
template <typename param_set, typename result_type>
static std::map<param_set, result_type> cached_values{};

template <typename ReturnType, typename... Args>
struct static_cached_promise_type {
  using param_set = std::tuple<std::remove_cvref_t<Args>...>;
  using result_type = std::remove_cvref_t<ReturnType>;
  using value_type =
      decltype(cached_values<param_set, result_type>)::value_type;

  std::optional<param_set> key_;
  std::optional<ReturnType> foundValue_;

  static_cached_promise_type(auto &&...args)
    requires AtLeastOneArgument<decltype(args)...>
  {
    key_.emplace(args...);

    auto it = cached_values<param_set, result_type>.find(*key_);

    if (it != cached_values<param_set, result_type>.end()) {
      foundValue_ = it->second;
    }
  }

  auto get_return_object() -> static_cache<ReturnType> {
    return static_cache{&foundValue_};
  }

  void unhandled_exception() noexcept {}

  void return_value(auto &&retval) noexcept {
    assert(key_);
    foundValue_ = std::forward<ReturnType>(retval);
    cached_values<param_set, result_type>.insert(
        value_type{std::move(*key_), (retval)});
  }

  auto initial_suspend() noexcept {
    return suspend_if{.should_suspend = foundValue_.has_value()};
  }
  std::suspend_never final_suspend() noexcept { return {}; }
};

namespace std {

template <class R, class... Args>
  requires requires { typename R::template promise_type<Args...>; }
struct coroutine_traits<R, Args...> {
  using promise_type = typename R::template promise_type<Args...>;
};

} // namespace std

static_cache<int> coro(int i, int j) { co_return i + j; }
