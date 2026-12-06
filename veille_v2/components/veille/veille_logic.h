#pragma once
// The logic of the page without LVGL, so tests/test_logic.cpp checks it on a computer: where every part of the page
// stands (design/v1/cotes.md, track A "Bandeau", drawn for the Waveshare ESP32-S3-Touch-LCD-4B, with the time on two
// flip cards of design/v2/cotes.md), whether the music
// shows, and the clock of the track.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

namespace esphome::veille {

// The most entities the page shows (the template sends at most this many): two rows of three.
constexpr int MAX_ITEMS = 6;

// ---- Sizes of the board ----

// What the layout needs of a board, in its pixels: millimetres through ui::mm() and the line heights of its fonts.
// The C++ of the saver fills it from the screen (Metrics::of_screen in veille.cpp); the tests fill it with the 4B's.
struct Metrics {
  int width = 0, height = 0;  // the glass
  int margin = 0;             // ui::mm(1): the edge of the glass, the most the screen moves the saver (burn-in)
  int gap = 0;                // ui::mm(3): between the header and the rest, the radius of the band
  int small = 0;              // ui::mm(2): between two cells, inside the band
  int one = 0;                // ui::mm(1)
  int key = 0;                // ui::mm(10): a key, the cover
  int bar = 0;                // the progress bar's height
  int wide_cell = 0;          // ui::mm(24): a cell at least this wide takes its icon on a disc at the left
  int digits = 0, digits_large = 0, value = 0, headline = 0, title = 0, body_large = 0, body = 0, icon = 0,
      icon_small = 0;         // line heights of Font::DIGITS, DIGITS_LARGE, VALUE, HEADLINE, TITLE, BODY_LARGE, BODY,
                              // ICON, ICON_SMALL
  int times = 0;              // the width of a time beside the bar: ui::text_width("00:00", Font::BODY), or of
                              // "0:00:00" for a track of an hour or more
  int pair = 0, pair_large = 0;  // the width of "88" in Font::DIGITS and DIGITS_LARGE: a flip card's digits
};

struct Rect {
  int x = 0, y = 0, w = 0, h = 0;
  bool operator==(const Rect &o) const { return x == o.x && y == o.y && w == o.w && h == o.h; }
};

// ---- The page ----

// How a cell of an entity is drawn, by its size: icon, value and name stacked and centred (a narrow high cell), the
// icon at the left of the value and the name (a narrow low cell), or the icon on a disc at the left (a wide cell).
enum class CellKind : uint8_t { STACKED, COMPACT, WIDE };

// The keys of the band, left to right.
enum Key : uint8_t { VOL_DOWN, PREVIOUS, PLAY_PAUSE, NEXT, VOL_UP, KEYS, NONE = KEYS };

struct Page {
  bool music = false;
  // The header: the time on two flip cards (the hours, the minutes) with a dot between them, as Tessera's flip_clock.
  // With the music, the cards in DIGITS at the left and the weekday and the date on two lines at the right; without,
  // the cards in DIGITS_LARGE (`large`) in the middle and the date under them.
  bool header = true;  // false: no room for it above the band (a small glass), the band alone
  bool large = false;  // the cards' digits: DIGITS_LARGE, else DIGITS
  Rect cards[2];       // the hours' card, the minutes' card
  int card_pad = 0;    // from the top of a card to the top of its digits' line
  Rect dot;            // the seconds' dot, in the middle of the room between the cards
  Rect suffix;         // AM or PM of a 12-hour clock, at the foot of the minutes' card, inside it
  Rect weekday, date;
  // The entities: up to `shown` cells, `cols` a row, `cell_gap` between two.
  Rect grid;
  int cols = 3, rows = 0, shown = 0, cell_w = 0, cell_h = 0, cell_gap = 0;
  CellKind kind = CellKind::COMPACT;
  // The band of the music.
  Rect band, cover, badge_icon, badge, title, elapsed, total, bar;
  Rect keys[KEYS];
  bool key_shown[KEYS] = {};
};

// Where the music's keys stand in `x`..`x + w`: the keys of `wanted` (volume down, previous, play, next, volume up),
// `size` across, spaced by `gap` or less, the row in the middle. The volume keys go first when the row does not fit.
inline void place_keys(Page &p, const bool wanted[KEYS], int x, int y, int w, int size, int gap, int least_gap) {
  bool shown[KEYS];
  for (int i = 0; i < KEYS; ++i) shown[i] = wanted[i];
  for (int pass = 0; pass < 2; ++pass) {
    int n = 0;
    for (bool s : shown) n += s ? 1 : 0;
    const int g = n > 1 ? std::min(gap, (w - n * size) / (n - 1)) : 0;
    if (n > 1 && g < least_gap && pass == 0 && (shown[VOL_DOWN] || shown[VOL_UP])) {
      shown[VOL_DOWN] = shown[VOL_UP] = false;
      continue;
    }
    const int row = n * size + (n > 1 ? (n - 1) * g : 0);
    int kx = x + (w - row) / 2;
    for (int i = 0; i < KEYS; ++i) {
      p.key_shown[i] = shown[i];
      p.keys[i] = shown[i] ? Rect{kx, y, size, size} : Rect{};
      if (shown[i]) kx += size + g;
    }
    return;
  }
}

// The cells of `n` entities in `area`, `cols` a row (fewer when there are fewer), `gap` between two, as many rows as
// fit.
inline void place_grid(Page &p, int n, Rect area, int cols, int gap, const Metrics &m) {
  p.grid = area;
  p.cell_gap = gap;
  if (n > MAX_ITEMS) n = MAX_ITEMS;
  const int least = m.title + m.body + 2;  // a compact cell's value and name
  int rows = 0;
  if (n > 0 && area.h >= least && area.w > 0) {
    if (cols > n) cols = n;
    rows = (n + cols - 1) / cols;
    const int fit = (area.h + gap) / (least + gap);
    if (rows > fit) rows = fit;
  }
  p.cols = cols < 1 ? 1 : cols;
  p.rows = rows;
  p.shown = rows ? std::min(n, rows * p.cols) : 0;
  if (!p.shown) return;
  p.cell_w = (area.w - (p.cols - 1) * gap) / p.cols;
  p.cell_h = (area.h - (rows - 1) * gap) / rows;
  const int stack = m.icon_small + m.headline + m.body;
  if (p.cell_w >= m.wide_cell) p.kind = CellKind::WIDE;
  else if (p.cell_h >= stack + 3 * m.one) p.kind = CellKind::STACKED;
  else p.kind = CellKind::COMPACT;
}

// The cell `i` of the grid: a last row that is not full stands in the middle.
inline Rect cell_rect(const Page &p, int i) {
  const int gap = p.cell_gap;
  const int col = i % p.cols, row = i / p.cols;
  const int in_row = row == p.rows - 1 ? p.shown - row * p.cols : p.cols;
  const int offset = (p.cols - in_row) * (p.cell_w + gap) / 2;
  return {p.grid.x + offset + col * (p.cell_w + gap), p.grid.y + row * (p.cell_h + gap), p.cell_w, p.cell_h};
}

// The whole page for `n` entities, with the music or without, and the keys the player has (`wanted`).
// The two flip cards from `x`, `y`: each as wide as "88" and as high as a line of its digits, with `pad` around them,
// `gap` between them; the dot in the middle of the gap, the suffix at the foot of the minutes' card.
inline void place_cards(Page &p, const Metrics &m, bool large, int x, int y, int pad, int gap) {
  p.large = large;
  p.card_pad = pad;
  const int w = (large ? m.pair_large : m.pair) + 2 * pad, h = (large ? m.digits_large : m.digits) + 2 * pad;
  p.cards[0] = {x, y, w, h};
  p.cards[1] = {x + w + gap, y, w, h};
  const int d = std::max(3, m.one * 3 / 2);
  p.dot = {x + w + (gap - d) / 2, y + (h - d) / 2, d, d};
  p.suffix = {p.cards[1].x + pad, y + h - pad - m.body, std::max(1, w - 2 * pad), m.body};
}


// The whole page for `n` entities, with the music or without, and the keys the player has (`wanted`).
inline Page layout(const Metrics &m, int n, bool music, const bool wanted[KEYS]) {
  Page p;
  p.music = music;
  const int M = m.margin, aw = m.width - 2 * M;
  if (!music) {
    // The cards in the middle at the top, in DIGITS_LARGE where they fit the width, the date under them, then the
    // cells in two or three columns over the rest of the glass.
    // DIGITS_LARGE with room around the digits, else DIGITS_LARGE held tighter, else DIGITS.
    bool large = true;
    int pad = m.small, gap = m.gap;
    if (2 * (m.pair_large + 2 * pad) + gap > aw) pad = m.one, gap = m.small;
    if (2 * (m.pair_large + 2 * pad) + gap > aw) large = false;
    const int w = 2 * ((large ? m.pair_large : m.pair) + 2 * pad) + gap;
    place_cards(p, m, large, M + (aw - w) / 2, M, pad, gap);
    const int dy = M + p.cards[0].h + m.small;
    p.date = {M, dy, aw, m.body_large};
    const int y = dy + m.body_large + m.small;
    place_grid(p, n, {M, y, aw, m.height - M - y}, n > 4 ? 3 : 2, m.small, m);
    return p;
  }
  // The header: the cards in DIGITS at the left, the weekday and the date at the right half, in the middle of the
  // cards' height. The header and the rows of cells hold tighter than without the music (ui::mm(1)), so six entities
  // keep their two rows on the 4B.
  place_cards(p, m, false, M, M, m.one, m.small);
  const int card_h = p.cards[0].h;
  const int top = M + (card_h - 2 * m.body_large) / 2;
  p.weekday = {M + aw / 2, top, aw - aw / 2, m.body_large};
  p.date = {M + aw / 2, top + m.body_large, aw - aw / 2, m.body_large};
  // The band at the bottom: the cover and the words, the bar between the times, the keys.
  const int pad = m.small, cover = m.key;
  const int band_h = pad + cover + m.small + m.body + m.small + m.key + pad;
  int by = m.height - M - band_h;
  const int grid_y = M + card_h + m.one;
  if (by < grid_y) {
    // No room for the header above the band: the band alone, in the middle of the glass.
    p.header = false;
    by = std::max(0, (m.height - band_h) / 2);
  }
  p.band = {M, by, aw, band_h};
  p.cover = {M + pad, by + pad, cover, cover};
  const int tx = M + pad + cover + m.small, tw = aw - 2 * pad - cover - m.small;
  const int half = m.one / 2;
  const int badge_y = by + pad - half;
  p.badge_icon = {tx, badge_y + m.body / 2 - m.icon_small / 2, m.icon_small, m.icon_small};
  p.badge = {tx + m.icon_small + m.one, badge_y, tw - m.icon_small - m.one, m.body};
  p.title = {tx, by + pad + m.body - half, tw, m.title};
  // The title never under the mark of the badge by more than 2 px (the line of the icons is higher than the words').
  const int mark_bottom = p.badge_icon.y + p.badge_icon.h;
  if (mark_bottom - 2 > p.title.y) p.title.y = mark_bottom - 2;
  const int py = by + pad + cover + m.small, inner_x = M + pad, inner_w = aw - 2 * pad;
  const int times_w = m.times + m.small;
  p.elapsed = {inner_x, py, m.times, m.body};
  p.total = {inner_x + inner_w - times_w + m.small, py, m.times, m.body};
  p.bar = {inner_x + times_w, py + (m.body - m.bar) / 2, std::max(1, inner_w - 2 * times_w), m.bar};
  place_keys(p, wanted, inner_x, py + m.body + m.small, inner_w, m.key, m.small, m.one);
  if (p.header) place_grid(p, n, {M, grid_y, aw, by - m.one - grid_y}, 3, m.one, m);
  return p;
}

// ---- What the sensor says ----

// What a cell says in a tone: "on" (lit, open, at home, playing), "alert" (smoke, a leak, a problem), "" for the rest.
enum class Mood : uint8_t { NORMAL, ON, ALERT };
inline Mood mood_of(const char *tone) {
  if (!tone) return Mood::NORMAL;
  if (std::strcmp(tone, "on") == 0) return Mood::ON;
  if (std::strcmp(tone, "alert") == 0) return Mood::ALERT;
  return Mood::NORMAL;
}

// The name a cell shows under its value, "" for none: none when the person turned the names off (`names`) or gave
// this entity a dash ("-"), the person's own name (`own`, the option name_1 to name_6 of its place) when there is one,
// else Home Assistant's (`home`). The spaces around the person's are not kept.
inline std::string name_for(const char *home, const char *own, bool names) {
  if (!names) return "";
  std::string mine = own ? own : "";
  const size_t first = mine.find_first_not_of(' ');
  mine = first == std::string::npos ? "" : mine.substr(first, mine.find_last_not_of(' ') - first + 1);
  if (mine == "-") return "";
  if (!mine.empty()) return mine;
  return home ? home : "";
}

// Whether the band of the music shows: a player that plays, pauses or fills its buffer. Off, idle, standby, an
// unavailable player or none at all give the page to the entities.
inline bool music_shown(const char *state, const char *player) {
  if (!player || !*player || !state) return false;
  return std::strcmp(state, "playing") == 0 || std::strcmp(state, "paused") == 0 ||
         std::strcmp(state, "buffering") == 0;
}

// ---- The track ----

// Home Assistant's MediaPlayerEntityFeature: the bits of `media_features` that decide the keys.
constexpr uint32_t PAUSE = 1, VOLUME_SET = 4, VOLUME_MUTE = 8, PREVIOUS_TRACK = 16, NEXT_TRACK = 32,
                   VOLUME_STEP = 1024, PLAY = 16384;

// The keys a player has: a player that says nothing of its features gets previous, play and next. `volume`: the
// person's option.
inline void keys_of(uint32_t features, bool volume, bool out[KEYS]) {
  const uint32_t f = features ? features : (PAUSE | PLAY | PREVIOUS_TRACK | NEXT_TRACK);
  const bool vol = volume && (f & (VOLUME_SET | VOLUME_STEP));
  out[VOL_DOWN] = out[VOL_UP] = vol;
  out[PREVIOUS] = f & PREVIOUS_TRACK;
  out[PLAY_PAUSE] = f & (PAUSE | PLAY);
  out[NEXT] = f & NEXT_TRACK;
}

// Where the track stands now, in seconds: Home Assistant reports `position` at `position_at` (seconds since 1970);
// while it plays the screen counts on from there. Never beyond `duration` (0: unknown), never below 0.
inline uint32_t position_now(float position, uint32_t position_at, uint32_t epoch, bool playing, float duration) {
  double p = position > 0 ? position : 0;
  if (playing && epoch && position_at && epoch > position_at) p += double(epoch - position_at);
  if (duration > 0 && p > duration) p = duration;
  return static_cast<uint32_t>(p);
}

// The longest time the bar's ends write for a track of `duration` seconds, to measure their width.
inline const char *widest_time(float duration) { return duration >= 3600 ? "0:00:00" : "00:00"; }

// A time as the screen writes it ("21:47", "9:47 PM") in three parts: the hours, the minutes, and what follows them
// (" PM"), for the two flip cards and the suffix.
struct ClockParts {
  std::string hours, minutes, suffix;
};
inline ClockParts clock_parts(const std::string &text) {
  ClockParts p;
  const size_t colon = text.find(':');
  if (colon == std::string::npos) {
    p.hours = text;
    return p;
  }
  p.hours = text.substr(0, colon);
  size_t end = colon + 1;
  while (end < text.size() && text[end] >= '0' && text[end] <= '9') ++end;
  p.minutes = text.substr(colon + 1, end - colon - 1);
  size_t rest = end;
  while (rest < text.size() && text[rest] == ' ') ++rest;
  p.suffix = text.substr(rest);
  return p;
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

// ---- The cover ----

// A step of its own may show Home Assistant's pictures of its entity: a picture Home Assistant serves under
// /api/image_proxy/ is one. The template image `image.tessera_veille_pochette` of homeassistant/packages/ holds the
// cover of the player; its address needs the image's access token, which the sensor sends in two halves (`cover_a`,
// `cover_b`): an attribute's text stops at 48 bytes on its way to the screen, the token is 64 characters.
constexpr const char *COVER_PATH = "/api/image_proxy/image.tessera_veille_pochette?token=";
constexpr size_t MAX_ADDRESS = 512;  // the longest address the app takes for a picture

// A short mark of the track ("Evening Drive|Nova Coast"), so the address changes with every track: the image's own
// address stays the same while its token lasts, and the app keeps a picture by its address.
inline uint32_t track_mark(const char *title, const char *artist) {
  uint32_t h = 2166136261u;  // FNV-1a
  auto add = [&h](const char *t) {
    for (; t && *t; ++t) h = (h ^ static_cast<uint8_t>(*t)) * 16777619u;
  };
  add(title);
  add("|");
  add(artist);
  return h;
}

// The address of the cover, or "" when there is none to show: a half missing (no player, no cover, the sensor of an
// older package), a token with something else than letters, digits, '-' and '_', or an address too long.
inline std::string cover_address(const char *a, const char *b, uint32_t mark) {
  if (!a || !b || !*a || !*b) return "";
  const std::string token = std::string(a) + b;
  for (char c : token)
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '-' || c == '_'))
      return "";
  char v[16];
  std::snprintf(v, sizeof(v), "&v=%08x", static_cast<unsigned>(mark));
  std::string out = std::string(COVER_PATH) + token + v;
  return out.size() <= MAX_ADDRESS ? out : "";
}

// The title and the artist on one line: "Evening Drive · Nova Coast", either alone when the other is missing.
inline std::string track_text(const char *title, const char *artist) {
  const std::string t = title ? title : "", a = artist ? artist : "";
  if (t.empty()) return a;
  if (a.empty()) return t;
  return t + " \xC2\xB7 " + a;
}

}  // namespace esphome::veille
