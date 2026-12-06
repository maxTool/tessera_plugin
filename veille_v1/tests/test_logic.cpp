// Unit tests of the logic without LVGL (components/veille/veille_logic.h, icons.h), on a computer:
//   c++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -I components tests/test_logic.cpp -o /tmp/t && /tmp/t
#include "veille/icons.h"
#include "veille/veille_logic.h"
#include <cstdio>
#include <cstdlib>

using namespace esphome::veille;

static int failures = 0;
#define CHECK(cond)                                                    \
  do {                                                                 \
    if (!(cond)) {                                                     \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
      ++failures;                                                      \
    }                                                                  \
  } while (0)

int main() {
  // Columns: auto on a wide glass (1024 x 480 area), a square one (440 x 300) and a standing one (440 x 700).
  CHECK(columns_for(1, 1000, 400, 0) == 1);
  CHECK(columns_for(3, 1000, 400, 0) == 3);
  CHECK(columns_for(4, 1000, 400, 0) == 2);
  CHECK(columns_for(6, 1000, 400, 0) == 3);
  CHECK(columns_for(8, 1000, 400, 0) == 4);
  CHECK(columns_for(4, 440, 400, 0) == 2);
  CHECK(columns_for(7, 440, 400, 0) == 3);
  CHECK(columns_for(8, 440, 700, 0) == 2);
  // The person's choice, never more columns than entities, never more than four.
  CHECK(columns_for(8, 1000, 400, 2) == 2);
  CHECK(columns_for(2, 1000, 400, 4) == 2);
  CHECK(columns_for(8, 1000, 400, 9) == 4);

  // The grid fills the area with the gaps between the cells.
  const Grid g = grid_for(6, 1000, 400, 20, 0);
  CHECK(g.cols == 3 && g.rows == 2);
  CHECK(g.cols * g.cell_w + (g.cols - 1) * 20 <= 1000);
  CHECK(g.rows * g.cell_h + (g.rows - 1) * 20 <= 400);
  CHECK(grid_for(0, 100, 100, 10, 0).cell_w > 0);
  CHECK(grid_for(20, 1000, 400, 10, 0).rows == 2);  // at most MAX_ITEMS

  // Tones.
  CHECK(mood_of("on") == Mood::ON);
  CHECK(mood_of("alert") == Mood::ALERT);
  CHECK(mood_of("") == Mood::NORMAL);
  CHECK(mood_of(nullptr) == Mood::NORMAL);

  // Icons: with or without "mdi:", and the fallback.
  CHECK(icon_by_name("thermometer") == 0xF050F);
  CHECK(icon_by_name("mdi:spotify") == 0xF04C7);
  CHECK(icon_by_name("mdi:does-not-exist") == ICON_FALLBACK);
  CHECK(icon_by_name("") == ICON_FALLBACK);
  CHECK(icon_by_name(nullptr) == ICON_FALLBACK);

  // The track: counts on while it plays, stands still when paused, never beyond its length.
  CHECK(position_now(10, 1000, 1005, true, 200) == 15);
  CHECK(position_now(10, 1000, 1005, false, 200) == 10);
  CHECK(position_now(10, 1000, 2000, true, 200) == 200);
  CHECK(position_now(-3, 0, 0, true, 0) == 0);
  CHECK(duration_text(0) == "0:00");
  CHECK(duration_text(187) == "3:07");
  CHECK(duration_text(3753) == "1:02:33");
  CHECK(progress_width(50, 200, 400) == 100);
  CHECK(progress_width(300, 200, 400) == 400);
  CHECK(progress_width(10, 0, 400) == 0);

  if (failures) {
    std::printf("%d failure(s)\n", failures);
    return EXIT_FAILURE;
  }
  std::printf("veille logic: ok\n");
  return EXIT_SUCCESS;
}
