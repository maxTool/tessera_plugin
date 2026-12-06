#pragma once
// The logic of both screensavers without LVGL, so tests/test_logic.cpp checks it on a computer: the panel's grid and
// the music face's clock of the track.
#include <cstdint>
#include <cstdio>
#include <string>

namespace esphome::veille {

// ---- The panel's grid ----

// The most entities the panel shows (the template sends at most this many).
constexpr int MAX_ITEMS = 8;

struct Grid {
  int cols = 1, rows = 1;
  int cell_w = 0, cell_h = 0;
};

// How many columns `n` entities take in an area of `width` x `height` pixels. `columns` is the person's choice
// (1 to 4), 0 for auto: a wide glass puts them in rows of up to four, a square one in up to three, a standing one in
// two.
inline int columns_for(int n, int width, int height, int columns) {
  if (n < 1) n = 1;
  int cols = columns;
  if (cols <= 0) {
    const bool wide = width * 10 >= height * 13, tall = width * 10 < height * 8;
    if (n == 1) cols = 1;
    else if (tall) cols = 2;
    else if (wide) cols = n <= 3 ? n : (n == 4 ? 2 : (n <= 6 ? 3 : 4));
    else cols = n <= 4 ? 2 : 3;
  }
  if (cols > n) cols = n;
  if (cols > 4) cols = 4;
  return cols < 1 ? 1 : cols;
}

// The grid of `n` cells in an area of `width` x `height`, with `gap` pixels between two cells.
inline Grid grid_for(int n, int width, int height, int gap, int columns) {
  Grid g;
  if (n < 1) n = 1;
  if (n > MAX_ITEMS) n = MAX_ITEMS;
  g.cols = columns_for(n, width, height, columns);
  g.rows = (n + g.cols - 1) / g.cols;
  g.cell_w = (width - (g.cols - 1) * gap) / g.cols;
  g.cell_h = (height - (g.rows - 1) * gap) / g.rows;
  if (g.cell_w < 1) g.cell_w = 1;
  if (g.cell_h < 1) g.cell_h = 1;
  return g;
}

// What a cell says in a tone: "on" (lit, open, at home, playing), "alert" (smoke, a leak, a problem), "" for the rest.
enum class Mood : uint8_t { NORMAL, ON, ALERT };
inline Mood mood_of(const char *tone) {
  if (!tone) return Mood::NORMAL;
  const std::string t(tone);
  if (t == "on") return Mood::ON;
  if (t == "alert") return Mood::ALERT;
  return Mood::NORMAL;
}

// ---- The music face's track ----

// Where the track stands now, in seconds: Home Assistant reports `position` at `position_at` (seconds since 1970);
// while it plays the screen counts on from there. Never beyond `duration` (0: unknown), never below 0.
inline uint32_t position_now(float position, uint32_t position_at, uint32_t epoch, bool playing, float duration) {
  double p = position > 0 ? position : 0;
  if (playing && epoch && position_at && epoch > position_at) p += double(epoch - position_at);
  if (duration > 0 && p > duration) p = duration;
  return static_cast<uint32_t>(p);
}

// A length of time as a player writes it: "3:07", "1:02:33".
inline std::string duration_text(uint32_t seconds) {
  char out[16];
  const unsigned h = seconds / 3600, m = (seconds / 60) % 60, s = seconds % 60;
  if (h) std::snprintf(out, sizeof(out), "%u:%02u:%02u", h, m, s);
  else std::snprintf(out, sizeof(out), "%u:%02u", m, s);
  return out;
}

// The width of the progress bar's fill, of a bar `width` pixels wide.
inline int progress_width(uint32_t position, float duration, int width) {
  if (duration <= 0 || width <= 0) return 0;
  const double share = double(position) / duration;
  const int w = static_cast<int>(share * width + 0.5);
  return w < 0 ? 0 : (w > width ? width : w);
}

}  // namespace esphome::veille
