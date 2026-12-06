// Unit tests of the logic without LVGL (components/veille/veille_logic.h, icons.h), on a computer:
//   c++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -I components tests/test_logic.cpp -o /tmp/t && /tmp/t
#include "veille/icons.h"
#include "veille/veille_logic.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace esphome::veille;

static int failures = 0;
#define CHECK(cond)                                                    \
  do {                                                                 \
    if (!(cond)) {                                                     \
      std::printf("%s:%d: CHECK(%s)\n", __FILE__, __LINE__, #cond);    \
      ++failures;                                                      \
    }                                                                  \
  } while (0)

static bool same(Rect r, int x, int y, int w, int h) {
  const bool ok = r.x == x && r.y == y && r.w == w && r.h == h;
  if (!ok) std::printf("  got %d,%d %dx%d, want %d,%d %dx%d\n", r.x, r.y, r.w, r.h, x, y, w, h);
  return ok;
}

// The Waveshare ESP32-S3-Touch-LCD-4B, as design/v1/cotes.md measures it (480x480, 6.69 px a millimetre).
static Metrics waveshare4b() {
  Metrics m;
  m.width = m.height = 480;
  m.margin = 33, m.gap = 20, m.small = 13, m.one = 7, m.key = 67, m.bar = 7, m.wide_cell = 161;
  m.digits = 76, m.digits_large = 177, m.value = 46, m.headline = 33, m.title = 22, m.body_large = 26, m.body = 19,
  m.icon = 43, m.icon_small = 27;
  m.times = 39;
  return m;
}

// A CYD: 320x240, about 5.5 px a millimetre, smaller fonts.
static Metrics cyd() {
  Metrics m;
  m.width = 320, m.height = 240;
  m.margin = 28, m.gap = 17, m.small = 11, m.one = 6, m.key = 55, m.bar = 6, m.wide_cell = 132;
  m.digits = 48, m.digits_large = 88, m.value = 30, m.headline = 24, m.title = 18, m.body_large = 20, m.body = 16,
  m.icon = 30, m.icon_small = 20;
  m.times = 32;
  return m;
}

static const bool ALL_KEYS[KEYS] = {true, true, true, true, true};

static void test_playing_4b() {
  const Page p = layout(waveshare4b(), 6, true, ALL_KEYS);
  CHECK(p.music && p.header);
  // cotes.md: the time at 33,33, the weekday and the date right-aligned at y 52 and 78 (their labels take the right
  // half, so they never lie over the time).
  CHECK(same(p.time, 33, 33, 207, 76));
  CHECK(same(p.weekday, 240, 52, 207, 26));
  CHECK(same(p.date, 240, 78, 207, 26));
  CHECK(same(p.band, 33, 242, 414, 205));
  CHECK(same(p.cover, 46, 255, 67, 67));
  CHECK(same(p.badge_icon, 126, 248, 27, 27));
  CHECK(same(p.badge, 160, 252, 274, 19));
  CHECK(same(p.title, 126, 273, 308, 22));  // cotes.md 271, 2 px lower so the mark's line ends over it
  CHECK(same(p.elapsed, 46, 335, 39, 19));
  CHECK(same(p.total, 395, 335, 39, 19));
  CHECK(same(p.bar, 98, 341, 284, 7));
  const int xs[KEYS] = {46, 126, 206, 286, 366};
  for (int i = 0; i < KEYS; ++i) {
    CHECK(p.key_shown[i]);
    CHECK(same(p.keys[i], xs[i], 367, 67, 67));
  }
  // Six entities, three a row, as cotes.md: 129x47 at 33, 175, 317 and 122, 182.
  CHECK(p.shown == 6 && p.cols == 3 && p.rows == 2);
  CHECK(p.kind == CellKind::COMPACT);
  CHECK(same(cell_rect(p, 0, 13), 33, 122, 129, 47));
  CHECK(same(cell_rect(p, 2, 13), 317, 122, 129, 47));
  CHECK(same(cell_rect(p, 4, 13), 175, 182, 129, 47));
  CHECK(same(cell_rect(p, 5, 13), 317, 182, 129, 47));
}

static void test_without_music_4b() {
  const Page p = layout(waveshare4b(), 6, false, ALL_KEYS);
  CHECK(!p.music);
  CHECK(same(p.time, 33, 20, 414, 159));  // its digits' line of 177 px, its label stopping where the date starts
  CHECK(same(p.date, 33, 179, 414, 26));
  CHECK(p.shown == 6 && p.cols == 3 && p.rows == 2);
  CHECK(p.kind == CellKind::STACKED);
  CHECK(same(cell_rect(p, 0, 13), 33, 225, 129, 104));
  CHECK(same(cell_rect(p, 3, 13), 33, 342, 129, 104));
  CHECK(same(cell_rect(p, 5, 13), 317, 342, 129, 104));
  // Four entities: two columns of wide cells.
  const Page four = layout(waveshare4b(), 4, false, ALL_KEYS);
  CHECK(four.cols == 2 && four.rows == 2 && four.kind == CellKind::WIDE);
  // None: no cell.
  CHECK(layout(waveshare4b(), 0, false, ALL_KEYS).shown == 0);
}

static void test_fewer_entities_4b() {
  // Two entities with the music: one row, in the middle, high enough to stack.
  const Page p = layout(waveshare4b(), 2, true, ALL_KEYS);
  CHECK(p.shown == 2 && p.cols == 2 && p.rows == 1);
  // Five: the last row of two in the middle.
  const Page five = layout(waveshare4b(), 5, true, ALL_KEYS);
  CHECK(five.shown == 5);
  CHECK(same(cell_rect(five, 3, 13), 33 + (129 + 13) / 2, 182, 129, 47));
  // More than six: six.
  CHECK(layout(waveshare4b(), 9, true, ALL_KEYS).shown == 6);
}

static void test_keys() {
  // A player without volume: three keys in the middle of the band.
  bool keys[KEYS];
  keys_of(PAUSE | PLAY | PREVIOUS_TRACK | NEXT_TRACK, true, keys);
  CHECK(!keys[VOL_DOWN] && !keys[VOL_UP] && keys[PLAY_PAUSE]);
  const Page p = layout(waveshare4b(), 6, true, keys);
  CHECK(!p.key_shown[VOL_DOWN] && p.key_shown[PREVIOUS] && p.key_shown[NEXT]);
  CHECK(p.keys[PLAY_PAUSE].x == 206);  // the play key keeps the middle
  // Spotify's features (volume set, previous, next, play, pause): five keys; the person's option off: three.
  keys_of(1083 | PLAY, true, keys);
  CHECK(keys[VOL_DOWN] && keys[VOL_UP] && keys[PREVIOUS] && keys[NEXT] && keys[PLAY_PAUSE]);
  keys_of(1083 | PLAY, false, keys);
  CHECK(!keys[VOL_DOWN] && !keys[VOL_UP]);
  // Nothing said of the features: previous, play and next.
  keys_of(0, true, keys);
  CHECK(!keys[VOL_DOWN] && keys[PREVIOUS] && keys[PLAY_PAUSE] && keys[NEXT]);
}

static void test_small_glass() {
  // The CYD: no room for the header above the band, nor for five keys; nothing outside the glass.
  const Metrics m = cyd();
  const Page p = layout(m, 6, true, ALL_KEYS);
  CHECK(!p.header && p.shown == 0);
  CHECK(p.band.y >= 0 && p.band.y + p.band.h <= m.height);
  CHECK(!p.key_shown[VOL_DOWN] && !p.key_shown[VOL_UP] && p.key_shown[PLAY_PAUSE]);
  for (int i = 0; i < KEYS; ++i)
    if (p.key_shown[i]) CHECK(p.keys[i].x >= p.band.x && p.keys[i].x + p.keys[i].w <= p.band.x + p.band.w);
  // Without the music the cells fit under the clock, or are left out.
  const Page rest = layout(m, 6, false, ALL_KEYS);
  for (int i = 0; i < rest.shown; ++i) {
    const Rect c = cell_rect(rest, i, m.small);
    CHECK(c.y + c.h <= m.height && c.x + c.w <= m.width);
  }
}

static void test_large_glass() {
  // A 10-inch glass, 1280x800: everything inside, the cells wide.
  Metrics m = waveshare4b();
  m.width = 1280, m.height = 800, m.wide_cell = 120;
  const Page p = layout(m, 6, true, ALL_KEYS);
  CHECK(p.header && p.shown == 6 && p.kind == CellKind::WIDE);
  CHECK(p.band.x + p.band.w <= 1280 && p.band.y + p.band.h <= 800);
  const Rect last = cell_rect(p, 5, m.small);
  CHECK(last.y + last.h <= p.band.y);
}

static void test_state() {
  CHECK(music_shown("playing", "media_player.spotify_maxime"));
  CHECK(music_shown("paused", "media_player.spotify_maxime"));
  CHECK(!music_shown("idle", "media_player.spotify_maxime"));
  CHECK(!music_shown("off", "media_player.spotify_maxime"));
  CHECK(!music_shown("playing", ""));
  CHECK(!music_shown(nullptr, nullptr));
  CHECK(mood_of("on") == Mood::ON && mood_of("alert") == Mood::ALERT && mood_of("") == Mood::NORMAL);
  CHECK(mood_of(nullptr) == Mood::NORMAL);
  CHECK(digits_only("9:47 PM") == "9:47");
  CHECK(digits_only("21:47") == "21:47");
  CHECK(track_text("Evening Drive", "Nova Coast") == "Evening Drive \xC2\xB7 Nova Coast");
  CHECK(track_text("Evening Drive", "") == "Evening Drive");
  CHECK(track_text(nullptr, "Nova Coast") == "Nova Coast");
}

static void test_clock() {
  ClockParts c = clock_parts("21:47");
  CHECK(c.hours == "21" && c.minutes == "47" && c.suffix.empty());
  c = clock_parts("9:47 PM");
  CHECK(c.hours == "9" && c.minutes == "47" && c.suffix == "PM");
  c = clock_parts("--");
  CHECK(c.hours == "--" && c.minutes.empty());
  // The colon of a 64 px digit whose ink runs from 15 to 61 of its 76 px line: two dots of 6 px, inside the line.
  const Colon k = colon_for(15, 61, 76);
  CHECK(k.size == 6 && k.width == 18);
  CHECK(k.upper > 15 && k.lower > k.upper + k.size && k.lower + k.size <= 61);
  CHECK(std::string(widest_time(214)) == "00:00" && std::string(widest_time(3753)) == "0:00:00");
}

static void test_cover() {
  const std::string a(32, 'a'), b(32, 'b');
  const uint32_t mark = track_mark("Evening Drive", "Nova Coast");
  const std::string address = cover_address(a.c_str(), b.c_str(), mark);
  CHECK(address.rfind("/api/image_proxy/image.tessera_veille_pochette?token=" + a + b + "&v=", 0) == 0);
  CHECK(address.size() == std::strlen(COVER_PATH) + 64 + 11);
  // Another track, another address; the same track, the same.
  CHECK(cover_address(a.c_str(), b.c_str(), track_mark("Morning", "Nova Coast")) != address);
  CHECK(cover_address(a.c_str(), b.c_str(), track_mark("Evening Drive", "Nova Coast")) == address);
  CHECK(track_mark("ab", "c") != track_mark("a", "bc"));
  // A half missing: no cover.
  CHECK(cover_address("", b.c_str(), mark).empty());
  CHECK(cover_address(a.c_str(), "", mark).empty());
  CHECK(cover_address(nullptr, nullptr, mark).empty());
  // Something else than a token: no cover.
  CHECK(cover_address("abc&x=1", "def", mark).empty());
  CHECK(cover_address("../..", "def", mark).empty());
  // Too long for the app: no cover; at the limit: the address.
  const size_t room = MAX_ADDRESS - std::strlen(COVER_PATH) - 11;
  const std::string half(room / 2, 'x'), rest(room - room / 2, 'y');
  CHECK(cover_address(half.c_str(), rest.c_str(), mark).size() == MAX_ADDRESS);
  CHECK(cover_address(half.c_str(), (rest + "y").c_str(), mark).empty());
}

static void test_track() {
  CHECK(position_now(81, 1000, 1010, true, 214) == 91);
  CHECK(position_now(81, 1000, 1010, false, 214) == 81);
  CHECK(position_now(210, 1000, 1100, true, 214) == 214);
  CHECK(position_now(-3, 0, 0, true, 0) == 0);
  CHECK(duration_text(81) == "1:21");
  CHECK(duration_text(214) == "3:34");
  CHECK(duration_text(3753) == "1:02:33");
  CHECK(progress_width(81, 214, 284) == 107);
  CHECK(progress_width(0, 0, 284) == 0);
  CHECK(progress_width(400, 214, 284) == 284);
}

static void test_icons() {
  CHECK(icon_by_name("thermometer") == 0xF050F);
  CHECK(icon_by_name("mdi:lightbulb") == 0xF0335);
  CHECK(icon_by_name("not-an-icon") == ICON_FALLBACK);
  CHECK(icon_by_name(nullptr) == ICON_FALLBACK);
  CHECK(icon_by_name("spotify") == 0xF04C7);
}

int main() {
  test_playing_4b();
  test_without_music_4b();
  test_fewer_entities_4b();
  test_keys();
  test_small_glass();
  test_large_glass();
  test_state();
  test_clock();
  test_cover();
  test_track();
  test_icons();
  if (failures) {
    std::printf("veille logic: %d failed\n", failures);
    return EXIT_FAILURE;
  }
  std::printf("veille logic: ok\n");
  return EXIT_SUCCESS;
}
