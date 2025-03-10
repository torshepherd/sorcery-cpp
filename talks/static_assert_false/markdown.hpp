#pragma once

#include "external/ctre.hpp"
#include "external/fmt-11.1.3/include/fmt/compile.h"
#include <algorithm>
#include <cstddef>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>

constexpr auto word = "Strawberry";

// template <char letter, int i = 0, int count = 0> struct count_letter {
//   static constexpr int value = std::conditional_t<
//       (word[i] == '\0'),
//       // if
//       std::integral_constant<int, count>,
//       // else
//       std::conditional_t<word[i] == letter,
//                          // if letter matches
//                          count_letter<letter, i + 1, count + 1>,
//                          // else
//                          count_letter<letter, i + 1, count>>>::value;
// };

template <char letter, int i = 0, int count = 0> struct count_letter {
  static constexpr int value = std::conditional_t<
      (word[i] == '\0'),
      // if true:
      std::integral_constant<int, count>,
      // else:
      count_letter<letter, i + 1, count + (word[i] == letter ? 1 : 0)>>::value;
};

constexpr int count_strawberry = count_letter<'r'>::value;

namespace md {

namespace detail {

constexpr void constexpr_memset(char *buffer, char value, size_t size) {
  for (size_t i = 0; i < size; ++i)
    buffer[i] = value;
}

static constexpr auto centered_format_string = FMT_COMPILE("{0:^{1}}");
static constexpr auto left_format_string = FMT_COMPILE("{0}");

} // namespace detail

enum class alignment { start, center };

constexpr size_t number_of_slides(std::string_view markdown) {
  size_t splits = 0;
  for (const char *p = markdown.data(); *p && *(p + 1) && *(p + 2); ++p)
    if (*p == '-' && *(p + 1) == '-' && *(p + 2) == '-') ++splits;
  return splits - 1;
}

constexpr std::string_view nth_slide(size_t n, std::string_view markdown) {
  size_t count = 0;
  const char *begin = markdown.data();
  for (const char *p = markdown.data();
       *p && *(p + 1) && *(p + 2) && *(p + 3) && *(p + 4); ++p) {
    if (*p == '\n' && *(p + 1) == '-' && *(p + 2) == '-' && *(p + 3) == '-' &&
        *(p + 4) == '\n') {
      if (count == n) return std::string_view{begin, p};
      ++count;
      begin = p + 5; // newline + three dashes + newline
    }
  }
  // We must have found the last slide
  return std::string_view{begin, markdown.data() + markdown.size()};
}

template <size_t lines, size_t columns>
constexpr std::string render_slide(std::string_view markdown,
                                   alignment horizontal, alignment vertical,
                                   bool render_page_number) {
  char buffer[(lines * columns) + 2]{'\n' /* end is implicitly '\0' */};
  auto *begin = buffer + 1;
  detail::constexpr_memset(begin, ' ', lines * columns);

  const size_t columns_in_markdown = std::ranges::count(markdown, '\n') + 1uz;

  size_t padding_before = vertical == alignment::start ? 0
                          : vertical == alignment::center
                              ? ((lines - columns_in_markdown) / 2) * columns
                              : lines - columns_in_markdown;

  for (auto [line_number, line] :
       markdown | std::views::split('\n') | std::views::enumerate) {
    auto line_view = std::string_view{line.begin(), line.end()};
    if (line_view.starts_with("<!--")) continue;
    auto *write_to = padding_before + begin + (line_number * columns);
    if (horizontal == alignment::center) {
      fmt::format_to(write_to, detail::centered_format_string, line_view,
                     columns);
    } else {
      fmt::format_to(write_to, detail::left_format_string, line_view);
    }
  }
  return std::string(buffer, lines * columns);
}

} // namespace md