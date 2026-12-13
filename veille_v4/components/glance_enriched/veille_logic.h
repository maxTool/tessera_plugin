#pragma once
// The logic of the page without LVGL, so tests/test_logic.cpp checks it on a computer: where every part of the page
// stands (design/v1/cotes.md, track A "Bandeau", drawn for the Waveshare ESP32-S3-Touch-LCD-4B, with the time on two
// flip cards of design/v2/cotes.md), whether the music
// shows, and the clock of the track.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "icons.h"

namespace esphome::glance_enriched {

// The most entities the page shows (the template sends at most this many): two rows of three.
constexpr int MAX_ITEMS = 9;  // the most entities the list takes (the places 7 to 9 only while active: visible_only)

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
  int min_cell = 0;           // ui::mm(18): the narrowest a cell gets while another arrangement keeps it wider
  // Where the base line of each font's letters stands under the top of its line (its ascent), to set words of two
  // fonts on one base line (design/v6): Font::VALUE, HEADLINE, TITLE, BODY_LARGE, BODY.
  int base_value = 0, base_headline = 0, base_title = 0, base_body_large = 0, base_body = 0;
};

struct Rect {
  int x = 0, y = 0, w = 0, h = 0;
  bool operator==(const Rect &o) const { return x == o.x && y == o.y && w == o.w && h == o.h; }
};

// ---- The page ----

// How a cell of an entity is drawn, by its size: icon, value and name stacked and centred (a narrow high cell), the
// icon at the left of the value and the name (a narrow low cell), or the icon on a disc at the left (a wide cell).
enum class CellKind : uint8_t { STACKED, COMPACT, WIDE, ROW };

enum class Align : uint8_t { LEFT, CENTER, RIGHT };

// The keys of the band, left to right.
enum Key : uint8_t { VOL_DOWN, PREVIOUS, PLAY_PAUSE, NEXT, VOL_UP, KEYS, NONE = KEYS };

struct Page {
  bool music = false;
  // The header: the time on two flip cards (the hours, the minutes) with a dot between them, as Tessera's flip_clock,
  // always in the middle. With the music, the cards in DIGITS, the weather at their left (its icon over its
  // temperature) and the weekday over the date at their right; without, the cards in DIGITS_LARGE (`large`) and, under
  // them, one line with the weather at the left and the weekday and the date at the right (design/v3 track A, as
  // asked after design/v4).
  bool header = true;  // false: no room for it above the band (a small glass), the band alone
  bool large = false;  // the cards' digits: DIGITS_LARGE, else DIGITS
  Rect cards[2];       // the hours' card, the minutes' card
  int card_pad = 0;    // from the top of a card to the top of its digits' line
  Rect dot;            // the seconds' dot, in the middle of the room between the cards
  Rect suffix;         // AM or PM of a 12-hour clock, at the foot of the minutes' card, inside it
  Rect weekday, date;  // with the music the weekday over the date; without, the date's line holds both
  Align date_align = Align::RIGHT;
  // The weather, left-aligned in `weather`: with the music its icon over its temperature (`weather_stacked`), without
  // them side by side and its short words after them (the saver lays them out by their widths, leaving the date its
  // room). Left out while the sensor sends no weather.
  bool weather_shown = false, weather_stacked = false;
  Rect weather;
  // The entities: `shown` cells in `rows` rows of `row_count[]` cells (the fullest first), each row across the whole
  // `grid`, `cell_gap` between two cells and two rows.
  Rect grid;
  int rows = 0, row_count[3] = {}, shown = 0, cell_h = 0, cell_gap = 0;
  // The band of the music.
  // The entities as a list (veille v3, design/v5 track D): one row a cell across the grid, `cell_h` high.
  bool list = false;
  // The band of the music, compact (design/v5): the badge and the times (`total`, "47:28 / 1:50:25") on the first
  // line, the title then the artist under them, a thin bar across the band under the cover, the keys.
  Rect band, cover, badge_icon, badge, title, artist, elapsed, total, bar;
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

// The proportions a cell aims at: a little more than twice as wide as high, the value and its name beside the icon.
constexpr double CELL_RATIO = 2.2;

// The rows of `n` cells in `area`: 1, 2 or 3 rows, the fullest first, each across the whole width (5 cells: 3 then 2,
// the two wider). Of the arrangements where a cell holds a value and its name, the one whose narrowest cell is nearest
// CELL_RATIO, a cell under `min_cell` wide only when no other arrangement fits.
inline void place_grid(Page &p, int n, Rect area, int gap, const Metrics &m) {
  p.grid = area;
  p.cell_gap = gap;
  p.rows = p.shown = p.cell_h = 0;
  if (n > MAX_ITEMS) n = MAX_ITEMS;
  const int least = m.title + m.body + 2;  // a compact cell's value and name
  if (n <= 0 || area.w <= 0) return;
  double best = 0;
  for (int r = 1; r <= std::min(n, 3); ++r) {
    const int ch = (area.h - (r - 1) * gap) / r;
    if (ch < least) break;
    const int most = (n + r - 1) / r;
    const int cw = (area.w - (most - 1) * gap) / most;
    const double score = std::fabs(std::log(double(std::max(1, cw)) / ch / CELL_RATIO)) + (cw < m.min_cell ? 10 : 0);
    if (p.rows == 0 || score < best) {
      best = score;
      p.rows = r;
      p.cell_h = ch;
    }
  }
  if (!p.rows) return;
  for (int i = 0; i < 3; ++i) p.row_count[i] = i < p.rows ? n / p.rows + (i < n % p.rows ? 1 : 0) : 0;
  p.shown = n;
}

// The entities as a list: a row each across `area`, as high as the room shares out, at most two lines of words with
// a millimetre around them; all `n` of them while each holds a TITLE value.
inline void place_list(Page &p, int n, Rect area, const Metrics &m) {
  p.grid = area;
  p.list = true;
  p.cell_gap = 0;
  if (n > MAX_ITEMS) n = MAX_ITEMS;
  p.rows = p.shown = p.cell_h = 0;
  if (n <= 0 || area.w <= 0) return;
  const int least = m.title + 2, most = std::max(m.headline, m.body_large) + 4 * m.one;
  const int fit = area.h / least;
  p.shown = std::min(n, fit);
  if (!p.shown) return;
  p.rows = 1;  // one row of fonts: every line shares one size of value (row_of)
  p.row_count[0] = p.shown;
  p.cell_h = std::min(area.h / p.shown, most);
}

// The cell `i` of the grid: its row, and its place in that row, which shares the whole width with the row's others.
inline Rect cell_rect(const Page &p, int i) {
  if (p.list) return {p.grid.x, p.grid.y + i * p.cell_h, p.grid.w, p.cell_h};
  const int gap = p.cell_gap;
  int row = 0;
  while (row < p.rows - 1 && i >= p.row_count[row]) i -= p.row_count[row++];
  const int k = std::max(1, p.row_count[row]);
  const int cw = (p.grid.w - (k - 1) * gap) / k;
  return {p.grid.x + i * (cw + gap), p.grid.y + row * (p.cell_h + gap), cw, p.cell_h};
}

// How a cell of that size is drawn: the icon on a disc when it is wide enough, stacked when it is high enough, else
// compact.
inline CellKind kind_of(const Rect &r, const Metrics &m);

// How the cell `i` of the page is drawn: a row of the list, else by its size.
inline CellKind kind_at(const Page &p, int i, const Metrics &m) {
  return p.list ? CellKind::ROW : kind_of(cell_rect(p, i), m);
}

inline CellKind kind_of(const Rect &r, const Metrics &m) {
  if (r.w >= m.wide_cell) return CellKind::WIDE;
  if (r.h >= m.icon_small + m.headline + m.body + 3 * m.one) return CellKind::STACKED;
  return CellKind::COMPACT;
}

// The font of a cell's value, largest first: Font::VALUE, HEADLINE or TITLE.
enum class ValueFont : uint8_t { VALUE, HEADLINE, TITLE };

inline int value_height(ValueFont f, const Metrics &m) {
  return f == ValueFont::VALUE ? m.value : (f == ValueFont::HEADLINE ? m.headline : m.title);
}

// The width a cell of that kind leaves its value: compact, beside the icon; stacked, the cell less a millimetre each
// side; wide, beside the icon's disc (the saver lays them out the same way).
inline int value_room(const Rect &r, CellKind k, const Metrics &m) {
  if (k == CellKind::COMPACT) {
    const int p = m.one * 6 / 5;
    return std::max(1, r.w - p - (p + m.icon_small + m.one));
  }
  if (k == CellKind::STACKED) return std::max(1, r.w - 2 * m.one);
  if (k == CellKind::ROW) return std::max(1, r.w / 2 - m.one);  // the value at the right, the name in the other half
  const int pad = m.small, disc = std::min(r.h - 2 * pad, m.one * 13 / 2);
  return std::max(1, r.w - pad - (pad + disc + m.small));
}

// The largest font whose value (`widths`: its width in VALUE, HEADLINE and TITLE) fits the cell's width and, with its
// name and the icon of a stacked cell, its height, whatever the kind of cell; TITLE when none does.
inline ValueFont value_font(const Rect &r, CellKind k, const int widths[3], bool named, const Metrics &m) {
  const int nh = named ? m.body : 0, room = value_room(r, k, m);
  for (ValueFont f : {ValueFont::VALUE, ValueFont::HEADLINE}) {
    if (k == CellKind::ROW && f == ValueFont::VALUE) continue;  // a list's values stay with its names' size
    const int around = k == CellKind::ROW       ? 2
                       : k == CellKind::STACKED ? m.icon_small + 2 * m.one
                       : (k == CellKind::WIDE && f == ValueFont::VALUE) ? 2 * m.small
                                                                         : 2;
    const int under = k == CellKind::ROW ? 0 : nh;  // a row's name stands beside its value
    if (widths[static_cast<int>(f)] <= room && value_height(f, m) + under + around <= r.h) return f;
  }
  return ValueFont::TITLE;
}

// The row of the grid cell `i` stands in.
inline int row_of(const Page &p, int i) {
  if (p.list) return 0;  // a list is one row of fonts
  int row = 0;
  while (row < p.rows - 1 && i >= p.row_count[row]) i -= p.row_count[row++];
  return row;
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


// The height of the line of the weather: its icon and its temperature side by side.
inline int weather_line(const Metrics &m) { return std::max(m.icon, m.headline); }

// The whole page for `n` entities, with the music or without, the keys the player has (`wanted`), and whether the
// sensor sends the weather.
inline Page layout(const Metrics &m, int n, bool music, const bool wanted[KEYS], bool weather = false) {
  Page p;
  p.music = music;
  p.weather_shown = weather;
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
    // Under the cards, one line: the weather at the left, the weekday and the date at the right.
    const int dy = M + p.cards[0].h + m.one;
    const int line = weather ? weather_line(m) : m.body_large;
    p.date = {M, dy + (line - m.body_large) / 2, aw - m.one, m.body_large};
    p.date_align = Align::RIGHT;
    if (weather) p.weather = {M + m.one, dy, aw - 2 * m.one, line};
    const int y = dy + line + m.small;
    place_list(p, n, {M + m.one, y, aw - 2 * m.one, m.height - M - y}, m);
    return p;
  }
  // The header: the cards in DIGITS in the middle; in the room at their left the weather, its icon over its
  // temperature, left-aligned; in the room at their right the weekday over the date, right-aligned. The header and the
  // rows of cells hold tighter than without the music (ui::mm(1)), so six entities keep their two rows on the 4B.
  const int cards_w = 2 * (m.pair + 2 * m.one) + m.small;
  place_cards(p, m, false, M + (aw - cards_w) / 2, M, m.one, m.small);
  const int card_h = p.cards[0].h;
  const int rx = p.cards[1].x + p.cards[1].w + m.gap, rw = std::max(1, M + aw - rx);
  const int top = M + (card_h - 2 * m.body_large) / 2;
  p.weekday = {rx, top, rw, m.body_large};
  p.date = {rx, top + m.body_large, rw, m.body_large};
  p.date_align = Align::RIGHT;
  if (weather) {
    p.weather = {M, M, std::max(1, p.cards[0].x - m.gap - M), card_h};
    p.weather_stacked = true;
  }
  const int grid_y = M + card_h + m.one;
  // The band at the bottom, compact: the cover and the words beside it, a thin bar under them, the keys.
  const int pad = m.small, cover = m.key;
  const int band_h = pad + cover + m.one + m.bar + m.small + m.key + pad;
  int by = m.height - M - band_h;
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
  // The times, "47:28 / 1:50:25", at the right of the badge's line; the badge in what is left.
  const int times_w = 2 * m.times + m.small;
  p.total = {tx + tw - times_w, badge_y, times_w, m.body};
  p.elapsed = {};
  p.badge = {tx + m.icon_small + m.one, badge_y, std::max(1, tw - m.icon_small - m.one - times_w - m.small), m.body};
  p.title = {tx, by + pad + m.body - half, tw, m.title};
  // The title never under the mark of the badge by more than 2 px (the line of the icons is higher than the words').
  const int mark_bottom = p.badge_icon.y + p.badge_icon.h;
  if (mark_bottom - 2 > p.title.y) p.title.y = mark_bottom - 2;
  p.artist = {tx, p.title.y + m.title, tw, m.body};
  const int inner_x = M + pad, inner_w = aw - 2 * pad;
  p.bar = {inner_x, by + pad + cover + m.one, inner_w, m.bar};
  place_keys(p, wanted, inner_x, p.bar.y + m.bar + m.small, inner_w, m.key, m.small, m.one);
  if (p.header) place_list(p, n, {M + m.one, grid_y, aw - 2 * m.one, by - m.one - grid_y}, m);
  return p;
}

// ---- What the sensor says ----

// What a cell says in a tone: "on" (lit, open, at home, playing), "alert" (smoke, a leak, a problem), "" for the rest.
// The tone may go on with the cell's own colours (cell_look): only the part before the first '|' is the mood.
enum class Mood : uint8_t { NORMAL, ON, ALERT };
inline Mood mood_of(const char *tone) {
  if (!tone) return Mood::NORMAL;
  const char *end = std::strchr(tone, '|');
  const size_t n = end ? static_cast<size_t>(end - tone) : std::strlen(tone);
  if (n == 2 && std::strncmp(tone, "on", 2) == 0) return Mood::ON;
  if (n == 5 && std::strncmp(tone, "alert", 5) == 0) return Mood::ALERT;
  return Mood::NORMAL;
}

// What a person wrote in the option of an entity's place (name_1 to name_6): an icon of Material Design Icons first,
// written "mdi:sofa", then a name ("mdi:sofa Salon", "mdi:sofa", "Salon", "-" for no name). The spaces around both are
// not kept.
struct Own {
  std::string icon, name;  // the icon without "mdi:", "" for none; the name, "" for none written
  std::string colour;      // the colours written last after a '#' ("ambre/bleu"), without the '#'; "" for none
};
inline Own own_of(const char *text) {
  Own o;
  std::string t = text ? text : "";
  // The rules of colour by state come after the first ';' (colours_for): not the icon's, the name's or the colours'.
  const size_t rules = t.find(';');
  if (rules != std::string::npos) t = t.substr(0, rules);
  auto trim = [](std::string v) {
    const size_t first = v.find_first_not_of(' ');
    return first == std::string::npos ? std::string() : v.substr(first, v.find_last_not_of(' ') - first + 1);
  };
  t = trim(t);
  // The colours, last: "#ambre", "#ambre/bleu", "#/bleu" (cell_colours).
  const size_t hash = t.rfind('#');
  if (hash != std::string::npos && (hash == 0 || t[hash - 1] == ' ') && t.find(' ', hash) == std::string::npos) {
    o.colour = t.substr(hash + 1);
    t = trim(t.substr(0, hash));
  }
  if (t.compare(0, 4, "mdi:") == 0) {
    const size_t space = t.find(' ');
    o.icon = t.substr(4, space == std::string::npos ? std::string::npos : space - 4);
    t = space == std::string::npos ? "" : trim(t.substr(space));
  }
  o.name = t;
  return o;
}

// ---- Typography (design/v6) ----

// A value as a number and its unit, to write the number large and the unit small beside it: "20,5 °C" is "20,5" and
// "°C", "38,4 %" is "38,4" and "%", "1043 W" is "1043" and "W". A time ("16:00"), a text ("À jour") or a number
// followed by more digits stays whole, in `number`.
struct ValueParts {
  std::string number, unit;
};
inline ValueParts split_value(const char *value) {
  ValueParts p;
  const std::string v = value ? value : "";
  size_t i = 0;
  if (i < v.size() && v[i] == '-') ++i;
  const size_t digits = i;
  while (i < v.size() && v[i] >= '0' && v[i] <= '9') ++i;
  if (i == digits) return {v, ""};
  if (i + 1 < v.size() && (v[i] == ',' || v[i] == '.') && v[i + 1] >= '0' && v[i + 1] <= '9') {
    ++i;
    while (i < v.size() && v[i] >= '0' && v[i] <= '9') ++i;
  }
  size_t u = i;
  while (u < v.size() && v[u] == ' ') ++u;
  const std::string unit = v.substr(u);
  for (char c : unit)
    if ((c >= '0' && c <= '9') || c == ':') return {v, ""};
  p.number = v.substr(0, i);
  p.unit = unit;
  return p;
}

// A text in capitals, for the small labels (names, the weekday, the weather's words, the band's badge): ASCII and the
// Latin letters with accents of the screen's languages (à to þ, œ, ÿ).
inline std::string capitals(const char *text) {
  std::string out = text ? text : "";
  for (size_t i = 0; i < out.size(); ++i) {
    unsigned char c = static_cast<unsigned char>(out[i]);
    if (c >= 'a' && c <= 'z') {
      out[i] = static_cast<char>(c - 32);
    } else if (c == 0xC3 && i + 1 < out.size()) {
      unsigned char d = static_cast<unsigned char>(out[i + 1]);
      if (d >= 0xA0 && d <= 0xBE && d != 0xB7) out[i + 1] = static_cast<char>(d - 0x20);  // à..þ, not ÷
      else if (d == 0xBF) out[i] = static_cast<char>(0xC5), out[i + 1] = static_cast<char>(0xB8);  // ÿ -> Ÿ
      ++i;
    } else if (c == 0xC5 && i + 1 < out.size() && static_cast<unsigned char>(out[i + 1]) == 0x93) {
      out[i + 1] = static_cast<char>(0x92);  // œ -> Œ
      ++i;
    } else if (c >= 0x80) {
      while (i + 1 < out.size() && (static_cast<unsigned char>(out[i + 1]) & 0xC0) == 0x80) ++i;  // other letters as they are
    }
  }
  return out;
}

// The name a cell shows under its value, "" for none: none when the person turned the names off (`names`) or wrote a
// dash ("-") for this entity, the person's own name (`own`, the option of its place) when there is one, else Home
// Assistant's (`home`).
inline std::string name_for(const char *home, const char *own, bool names) {
  if (!names) return "";
  const Own o = own_of(own);
  if (o.name == "-") return "";
  if (!o.name.empty()) return o.name;
  return home ? home : "";
}

// The icon of a cell: the person's own ("mdi:sofa" in the option of its place) when Tessera's set holds it, else the
// one Home Assistant sends (`home`), else the generic icon.
inline uint32_t icon_for(const char *home, const char *own) {
  const uint32_t mine = icon_named(own_of(own).icon.c_str());
  return mine ? mine : icon_by_name(home);
}

// ---- The weather ----

// The colour of the weather's icon by its state (design/v3/nuancier_meteo.png): the saver gives each a role of the
// theme (veille.cpp, tint_role). AMBER the sun, a break in the clouds and the storm; PURPLE the clear night; BLUE the
// rain; WHITE the clouds, the snow and the wind; GREY the fog; RED the exceptional.
enum class Tint : uint8_t { AMBER, PURPLE, BLUE, WHITE, GREY, RED };

// How the weather of Home Assistant's state `state` looks: an icon of Tessera's set, its tint, and the key of its
// short words in the plugin's translations (part "screen"). No icon for a state it does not know (unavailable,
// unknown): the line of the weather is then left out.
struct WeatherLook {
  uint32_t icon = 0;
  Tint tint = Tint::WHITE;
  const char *key = "";
};
inline WeatherLook weather_look(const char *state) {
  struct Row {
    const char *state;
    WeatherLook look;
  };
  static const Row ROWS[] = {
      {"sunny", {0xF0599, Tint::AMBER, "weather_sunny"}},
      {"clear-night", {0xF0594, Tint::PURPLE, "weather_clear_night"}},
      {"partlycloudy", {0xF0595, Tint::AMBER, "weather_partlycloudy"}},
      {"cloudy", {0xF0590, Tint::WHITE, "weather_cloudy"}},
      {"fog", {0xF0591, Tint::GREY, "weather_fog"}},
      {"rainy", {0xF0597, Tint::BLUE, "weather_rainy"}},
      {"pouring", {0xF0596, Tint::BLUE, "weather_pouring"}},
      {"snowy", {0xF0598, Tint::WHITE, "weather_snowy"}},
      {"snowy-rainy", {0xF067F, Tint::BLUE, "weather_snowy_rainy"}},
      {"hail", {0xF0592, Tint::WHITE, "weather_hail"}},
      {"lightning", {0xF0593, Tint::AMBER, "weather_lightning"}},
      {"lightning-rainy", {0xF067E, Tint::AMBER, "weather_lightning_rainy"}},
      {"windy", {0xF059D, Tint::WHITE, "weather_windy"}},
      {"windy-variant", {0xF059D, Tint::WHITE, "weather_windy_variant"}},
      {"exceptional", {0xF05D6, Tint::RED, "weather_exceptional"}},
  };
  if (state)
    for (const Row &r : ROWS)
      if (std::strcmp(state, r.state) == 0) return r.look;
  return {};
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

// ---- Colours the person picks ----

// A colour of the options `clock_colour` and `text_colour`, by its value in the manifest; the saver gives each a role
// of the theme (veille.cpp, role_of): never a colour as a number. An unknown value is `fallback`.
enum class Hue : uint8_t { AMBER, WHITE, BLUE, GREEN, PURPLE, RED };
inline Hue hue_of(const char *value, Hue fallback) {
  if (!value) return fallback;
  static const struct {
    const char *name;
    Hue hue;
  } HUES[] = {{"amber", Hue::AMBER}, {"white", Hue::WHITE}, {"blue", Hue::BLUE},
              {"green", Hue::GREEN}, {"purple", Hue::PURPLE}, {"red", Hue::RED}};
  for (const auto &h : HUES)
    if (std::strcmp(value, h.name) == 0) return h.hue;
  return fallback;
}

// The ground of the entities' tiles, the option `tile_colour`: the card (the default), a lighter grey, a blue, an
// amber, a green, a purple or a red tint, or none (the tile's words straight on the black glass). An unknown value is
// the card.
enum class Ground : uint8_t { CARD, RAISED, BLUE, AMBER, NONE, GREEN, PURPLE, RED };
inline Ground ground_of(const char *value) {
  if (!value) return Ground::CARD;
  if (std::strcmp(value, "raised") == 0) return Ground::RAISED;
  if (std::strcmp(value, "blue") == 0) return Ground::BLUE;
  if (std::strcmp(value, "amber") == 0) return Ground::AMBER;
  if (std::strcmp(value, "none") == 0) return Ground::NONE;
  if (std::strcmp(value, "green") == 0) return Ground::GREEN;
  if (std::strcmp(value, "purple") == 0) return Ground::PURPLE;
  if (std::strcmp(value, "red") == 0) return Ground::RED;
  return Ground::CARD;
}

// ---- A cell's own colours ----

// The colours a person writes last in the option of an entity's place (name_1 to name_6), after a '#': the text's
// colour, then a '/' and the tile's ground, either may be left out: "mdi:sofa Salon #ambre/bleu", "Salon #vert",
// "#/aucun". French or English words, any case. Text: blanc, ambre, bleu, vert, violet, rouge (white, amber, blue,
// green, purple, red). Ground: carte, gris, bleu, ambre, vert, violet, rouge, aucun (card, grey or raised, blue,
// amber, green, purple, red, none). A word it
// does not know leaves the option of the group Colours (text_colour, tile_colour) in place.
struct CellColours {
  bool has_text = false, has_ground = false;
  Hue text = Hue::WHITE;
  Ground ground = Ground::CARD;
  bool hidden = false;  // a rule "condition H" holds: the tile leaves the glass (visible_only)
};
// The colours of the words "ambre/bleu", "vert", "/aucun" (without the '#').
inline CellColours colours_of(const std::string &written) {
  CellColours c;
  if (written.empty()) return c;
  std::string w;
  for (char ch : written) w += (ch >= 'A' && ch <= 'Z') ? static_cast<char>(ch - 'A' + 'a') : ch;
  const size_t slash = w.find('/');
  const std::string text = w.substr(0, slash), ground = slash == std::string::npos ? "" : w.substr(slash + 1);
  static const struct {
    const char *word;
    Hue hue;
  } TEXTS[] = {{"blanc", Hue::WHITE}, {"white", Hue::WHITE},   {"ambre", Hue::AMBER},   {"amber", Hue::AMBER},
               {"bleu", Hue::BLUE},   {"blue", Hue::BLUE},     {"vert", Hue::GREEN},    {"green", Hue::GREEN},
               {"violet", Hue::PURPLE}, {"purple", Hue::PURPLE}, {"rouge", Hue::RED},   {"red", Hue::RED}};
  for (const auto &t : TEXTS)
    if (text == t.word) {
      c.has_text = true;
      c.text = t.hue;
    }
  static const struct {
    const char *word;
    Ground ground;
  } GROUNDS[] = {{"carte", Ground::CARD},  {"card", Ground::CARD},  {"gris", Ground::RAISED}, {"grey", Ground::RAISED},
                 {"gray", Ground::RAISED}, {"raised", Ground::RAISED}, {"bleu", Ground::BLUE}, {"blue", Ground::BLUE},
                 {"ambre", Ground::AMBER}, {"amber", Ground::AMBER}, {"aucun", Ground::NONE}, {"none", Ground::NONE},
                 {"vert", Ground::GREEN},  {"green", Ground::GREEN}, {"violet", Ground::PURPLE},
                 {"purple", Ground::PURPLE}, {"rouge", Ground::RED},  {"red", Ground::RED}};
  for (const auto &g : GROUNDS)
    if (ground == g.word) {
      c.has_ground = true;
      c.ground = g.ground;
    }
  return c;
}
inline CellColours cell_colours(const char *own) { return colours_of(own_of(own).colour); }

// ---- Colours by state ----

// After the tile's own colours, rules separated by ';', each a condition and the colours it gives, the first that
// holds winning: "mdi:sofa Salon #ambre ; >25 #rouge ; <18 #bleu", "Porte = #vert ; actif #rouge/ambre". A rule's
// colours take the place of the tile's own, part by part (a rule "#rouge" keeps the ground). Conditions:
//   >N <N >=N <=N   the number the value starts with ("21,5 °C" is 21.5); never true for a value without one
//   actif inactif   the tone is "on" (lit, open, at home, an update available...), or is not ("active", "inactive")
//   alerte          the tone is "alert" ("alert")
//   =texte          the value is that text, any case ("=Terminé")
// `value` and `tone` are the entity's from the sensor (labels, values, tones).

// The number a value starts with ("21,5 °C", "-3.5", "54 %"), false when it starts with none.
inline bool number_of(const char *value, double &out) {
  if (!value) return false;
  while (*value == ' ') ++value;
  std::string n;
  for (const char *p = value; *p; ++p) {
    const char c = *p;
    if ((c >= '0' && c <= '9') || (c == '-' && n.empty())) n += c;
    else if ((c == ',' || c == '.') && n.find('.') == std::string::npos && !n.empty()) n += '.';
    else break;
  }
  if (n.empty() || n == "-" ) return false;
  out = std::atof(n.c_str());
  return true;
}

inline CellColours colours_for(const char *own, const char *value, const char *tone) {
  CellColours result = cell_colours(own);
  const std::string text = own ? own : "";
  size_t at = text.find(';');
  if (at == std::string::npos) return result;
  auto trim = [](std::string v) {
    const size_t first = v.find_first_not_of(' ');
    return first == std::string::npos ? std::string() : v.substr(first, v.find_last_not_of(' ') - first + 1);
  };
  auto lower = [](std::string v) {
    for (char &c : v)
      if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    return v;
  };
  const Mood mood = mood_of(tone);
  double number = 0;
  const bool has_number = number_of(value, number);
  const std::string shown = lower(trim(value ? value : ""));
  while (at != std::string::npos) {
    const size_t next = text.find(';', at + 1);
    const std::string rule = trim(text.substr(at + 1, next == std::string::npos ? std::string::npos : next - at - 1));
    at = next;
    // The rule's action: colours after '#', or H (masquer, hide) as its last word, which takes the tile off the glass.
    const size_t hash = rule.rfind('#');
    std::string cond;
    CellColours give;
    bool hide = false;
    if (hash != std::string::npos) {
      cond = lower(trim(rule.substr(0, hash)));
      give = colours_of(lower(trim(rule.substr(hash + 1))));
    } else {
      const size_t space = rule.rfind(' ');
      const std::string act = lower(space == std::string::npos ? rule : rule.substr(space + 1));
      hide = act == "h" || act == "masquer" || act == "hide";
      if (!hide) continue;
      cond = lower(trim(space == std::string::npos ? std::string() : rule.substr(0, space)));
    }
    if (cond.empty() || (!hide && !give.has_text && !give.has_ground)) continue;
    bool holds = false;
    if (cond == "actif" || cond == "active" || cond == "on") holds = mood == Mood::ON;
    else if (cond == "inactif" || cond == "inactive" || cond == "off") holds = mood != Mood::ON;
    else if (cond == "alerte" || cond == "alert") holds = mood == Mood::ALERT;
    else if (cond[0] == '=') holds = trim(cond.substr(1)) == shown;
    else if (cond[0] == '>' || cond[0] == '<') {
      const bool or_equal = cond.size() > 1 && cond[1] == '=';
      double limit = 0;
      if (has_number && number_of(cond.c_str() + (or_equal ? 2 : 1), limit)) {
        if (cond[0] == '>') holds = or_equal ? number >= limit : number > limit;
        else holds = or_equal ? number <= limit : number < limit;
      }
    }
    if (!holds) continue;
    if (hide) {
      result.hidden = true;
      return result;
    }
    if (give.has_text) {
      result.has_text = true;
      result.text = give.text;
    }
    if (give.has_ground) {
      result.has_ground = true;
      result.ground = give.ground;
    }
    return result;
  }
  return result;
}

// ---- A bar with zones (Glance Enriched, design/v8 "piste à zones") ----

// A row of the list may carry a bar between its name and its value: a cursor at the value between a low and a high
// value, over zones of colour. The line of the tile says so with a rule of its own, after a ';', its scale: the low
// value, then each zone's colour and where it ends, the last ending at the high value:
//   "Salon = ; 10 bleu 18 vert 24 ambre 28 rouge 30"   blue from 10 to 18, green to 24, amber to 28, red to 30
//   "Lumière = #ambre ; 0..1000"                       one zone from 0 to 1000 in the line's colour (or blue)
// Short on purpose: a line of the option is 64 characters at most. The colours are the six of the plugin, in French or
// English (blanc, ambre, bleu, vert, violet, rouge); the limits go up from one to the next. A bar shows MAX_ZONES zones
// at most: the rest of the scale joins the last.
constexpr int MAX_ZONES = 5;
struct Bar {
  bool on = false;
  double low = 0, high = 0;
  int zones = 0;
  double edge[MAX_ZONES + 1] = {};  // zone i runs from edge[i] to edge[i + 1]
  Hue hue[MAX_ZONES] = {};
};

// A number written alone: "10", "-5", "17,5", "0.5".
inline bool plain_number(const std::string &t, double &out) {
  if (t.empty()) return false;
  for (size_t i = 0; i < t.size(); ++i) {
    const char c = t[i];
    if (!((c >= '0' && c <= '9') || c == ',' || c == '.' || (c == '-' && i == 0))) return false;
  }
  return number_of(t.c_str(), out);
}

// One rule as a bar's scale, false when it is none ("10..30", "10 bleu 18 vert 30"); `fallback` the colour of "low..high".
inline bool scale_of(const std::string &rule, Hue fallback, Bar &b) {
  std::string words[2 * MAX_ZONES + 8];
  int count = 0;
  for (size_t i = 0; i < rule.size();) {
    while (i < rule.size() && rule[i] == ' ') ++i;
    const size_t end = std::min(rule.find(' ', i), rule.size());
    if (end > i) {
      if (count == 2 * MAX_ZONES + 8) return false;
      words[count++] = rule.substr(i, end - i);
    }
    i = end;
  }
  Bar out;
  const size_t dots = count == 1 ? words[0].find("..") : std::string::npos;
  if (dots != std::string::npos) {
    // "low..high": one zone.
    if (!plain_number(words[0].substr(0, dots), out.low) || !plain_number(words[0].substr(dots + 2), out.high) ||
        out.high <= out.low)
      return false;
    out.zones = 1;
    out.hue[0] = fallback;
  } else {
    // "low colour limit colour limit ... high".
    if (count < 3 || count % 2 == 0) return false;
    double previous = 0;
    for (int k = 0; k < count; k += 2) {
      double limit = 0;
      if (!plain_number(words[k], limit) || (k > 0 && limit <= previous)) return false;
      previous = limit;
      if (k == 0) {
        out.low = limit;
        continue;
      }
      std::string word = words[k - 1];
      for (char &c : word)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
      const CellColours c = colours_of(word);
      if (!c.has_text) return false;
      if (out.zones == MAX_ZONES || (out.zones > 0 && out.hue[out.zones - 1] == c.text)) {
        out.edge[out.zones] = limit;  // the last zone goes on: no room for another, or the same colour again
        continue;
      }
      out.hue[out.zones++] = c.text;
      out.edge[out.zones] = limit;
    }
    out.high = previous;
  }
  out.edge[0] = out.low;
  out.edge[out.zones] = out.high;
  out.on = true;
  b = out;
  return true;
}

// The bar of a tile's own text (the part after '=' of its line): its first rule that is a scale, if any.
inline Bar bar_of(const char *own, Hue fallback) {
  Bar b;
  const std::string text = own ? own : "";
  for (size_t at = text.find(';'); at != std::string::npos;) {
    const size_t next = text.find(';', at + 1);
    const std::string rule = text.substr(at + 1, next == std::string::npos ? std::string::npos : next - at - 1);
    at = next;
    if (scale_of(rule, fallback, b)) return b;
  }
  return b;
}

// Where `value` stands on the bar, 0 at its low end and 1 at its high end (held to the bar).
inline double bar_fraction(const Bar &b, double value) {
  if (!b.on || b.high <= b.low) return 0;
  return std::min(1.0, std::max(0.0, (value - b.low) / (b.high - b.low)));
}

// The zone `value` stands in (the first below the low end, the last above the high end).
inline int zone_at(const Bar &b, double value) {
  for (int i = 0; i + 1 < b.zones; ++i)
    if (value < b.edge[i + 1]) return i;
  return std::max(0, b.zones - 1);
}

// ---- The order of the tiles ----

// The option `tiles` (a list the person reorders by dragging its lines): one line per tile, in the order they stand on
// the glass, left to right and row by row. A line names an entity by Home Assistant's name (the whole name, its
// beginning or a part of it, any case) or by its number in Home Assistant's order (1 to 6), then, after '=', the tile's own icon,
// name and colours as own_of reads them: "Requêtes DNS = mdi:dns DNS #amber/blue", "Salon", "3 = - #red". The
// entities no line names follow, in Home Assistant's order; a line that names no entity is left out.
struct Arrangement {
  int count = 0;
  int from[MAX_ITEMS] = {};  // the entity (its place in Home Assistant's lists) each tile on the glass shows
  int line[MAX_ITEMS] = {};  // the line of `tiles` it comes from, -1 for none
};

// What comes after the line's '=' (the tile's own icon, name and colours), "" without one.
inline const char *own_part(const char *line) {
  if (!line) return "";
  const char *eq = std::strchr(line, '=');
  if (!eq) return "";
  ++eq;
  while (*eq == ' ') ++eq;
  return eq;
}

inline Arrangement arrange(const char *const *labels, int n, const char *const *lines, int m) {
  Arrangement a;
  if (n > MAX_ITEMS) n = MAX_ITEMS;
  bool used[MAX_ITEMS] = {};
  auto lower = [](std::string v) {
    for (char &c : v)
      if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    return v;
  };
  auto trim = [](std::string v) {
    const size_t first = v.find_first_not_of(' ');
    return first == std::string::npos ? std::string() : v.substr(first, v.find_last_not_of(' ') - first + 1);
  };
  for (int j = 0; j < m && a.count < n; ++j) {
    const char *line = lines[j] ? lines[j] : "";
    const char *eq = std::strchr(line, '=');
    const std::string ref = lower(trim(std::string(line, eq ? static_cast<size_t>(eq - line) : std::strlen(line))));
    if (ref.empty()) continue;
    int found = -1;
    // A number: the entity's place in Home Assistant's order.
    if (ref.find_first_not_of("0123456789") == std::string::npos && ref.size() <= 2) {
      const int k = std::atoi(ref.c_str()) - 1;
      if (k >= 0 && k < n && !used[k]) found = k;
    }
    // The whole name, then its beginning, then a part of it ("Core" for "Home Assistant Core").
    for (int pass = 0; pass < 3 && found < 0; ++pass)
      for (int k = 0; k < n && found < 0; ++k) {
        if (used[k]) continue;
        const std::string name = lower(trim(labels[k] ? labels[k] : ""));
        const bool fits = pass == 0 ? name == ref
                          : pass == 1 ? name.compare(0, ref.size(), ref) == 0
                                      : name.find(ref) != std::string::npos;
        if (fits) found = k;
      }
    if (found < 0) continue;
    used[found] = true;
    a.from[a.count] = found;
    a.line[a.count] = j;
    ++a.count;
  }
  for (int k = 0; k < n; ++k)
    if (!used[k]) {
      a.from[a.count] = k;
      a.line[a.count] = -1;
      ++a.count;
    }
  return a;
}

// The places 1 to BASE_ITEMS of the list always show (but for a rule H); the places after it, 7 to 9, only while
// their entity is active or in alert (its tone "on" or "alert"): an update available, a door left open.
constexpr int BASE_ITEMS = 6;

// The tiles left on the glass: `order` (arrange) without those a rule hides ("Core = ; inactif H") nor those past
// BASE_ITEMS that are neither active nor in alert, the others keeping their order. `values`, `tones` and `lines` are
// the sensor's lists and the lines of `tiles`, as arrange's.
inline Arrangement visible_only(const Arrangement &order, const char *const *values, const char *const *tones,
                                const char *const *lines) {
  Arrangement out;
  for (int i = 0; i < order.count; ++i) {
    const int k = order.from[i];
    const char *own = order.line[i] >= 0 ? own_part(lines[order.line[i]]) : "";
    if (i >= BASE_ITEMS && mood_of(tones[k]) == Mood::NORMAL) continue;
    if (colours_for(own, values[k], tones[k]).hidden) continue;
    out.from[out.count] = k;
    out.line[out.count] = order.line[i];
    ++out.count;
  }
  return out;
}

}  // namespace esphome::glance_enriched
