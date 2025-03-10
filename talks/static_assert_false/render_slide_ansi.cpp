#include <string_view>

#include "markdown.hpp"

constexpr const char raw_markdown[] = {
#embed SLIDES_PATH suffix(, )
    0};

static constexpr std::string_view markdown{raw_markdown};

static_assert(
    // clang-format off
0
    // clang-format on
    ,
    [] {
      static constexpr auto slide = md::nth_slide(SLIDE_NUMBER, markdown);
      md::alignment horizontal =
          slide.find("center_horizontal") != std::string_view::npos
              ? md::alignment::center
              : md::alignment::start;
      md::alignment vertical =
          slide.find("center_vertical") != std::string_view::npos
              ? md::alignment::center
              : md::alignment::start;
      return md::render_slide<LINES - 2, COLUMNS>(slide, horizontal, vertical,
                                                  true);
    }());
