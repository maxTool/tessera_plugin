// Unit tests of the logic without LVGL (components/glance_enriched/veille_logic.h, icons.h), on a computer:
//   c++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -I components tests/test_logic.cpp -o /tmp/t && /tmp/t
#include "glance_enriched/icons.h"
#include "glance_enriched/veille_logic.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace esphome::glance_enriched;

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

// The Waveshare ESP32-S3-Touch-LCD-4B, as design/v1/cotes.md and design/v2/cotes.md measure it (480x480, 6.69 px a
// millimetre).
static Metrics waveshare4b() {
  Metrics m;
  m.width = m.height = 480;
  m.margin = 7, m.gap = 20, m.small = 13, m.one = 7, m.key = 67, m.bar = 7, m.wide_cell = 161;
  m.digits = 76, m.digits_large = 177, m.value = 46, m.headline = 33, m.title = 22, m.body_large = 26, m.body = 19,
  m.icon = 43, m.icon_small = 27;
  m.times = 39;
  m.pair = 73, m.pair_large = 171;
  m.min_cell = 120;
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
  m.pair = 55, m.pair_large = 100;
  m.min_cell = 99;
  return m;
}

static const bool ALL_KEYS[KEYS] = {true, true, true, true, true};

static void test_playing_4b() {
  const Page p = layout(waveshare4b(), 6, true, ALL_KEYS, true);
  CHECK(p.music && p.header);
  // A margin of ui::mm(1): two cards of 87x90 in the middle from 146,7, 13 px apart, the dot of 10 px between them; at
  // their left, from the margin to 20 px before them, the weather (its icon over its temperature); at their right, from
  // 20 px after them to the margin, the weekday over the date, right-aligned.
  CHECK(!p.large && p.card_pad == 7);
  CHECK(same(p.cards[0], 146, 7, 87, 90));
  CHECK(same(p.cards[1], 246, 7, 87, 90));
  CHECK(same(p.dot, 234, 47, 10, 10));
  CHECK(same(p.suffix, 253, 71, 73, 19));  // inside the minutes' card, at its foot
  CHECK(same(p.weekday, 353, 26, 120, 26) && same(p.date, 353, 52, 120, 26) && p.date_align == Align::RIGHT);
  CHECK(p.weather_shown && p.weather_stacked && same(p.weather, 7, 7, 119, 90));
  // Without the weather, the same cells.
  const Page alone = layout(waveshare4b(), 6, true, ALL_KEYS, false);
  CHECK(!alone.weather_shown && same(cell_rect(alone, 0), 14, 104, 452, 29));
  // The compact band (design/v5): 187 px high; the badge and the times ("47:28 / 1:50:25") on its first line, the title
  // then the artist under them beside the cover, a thin bar across it under the cover, the keys.
  CHECK(same(p.band, 7, 286, 466, 187));
  CHECK(same(p.cover, 20, 299, 67, 67));
  CHECK(same(p.badge_icon, 100, 292, 27, 27));
  CHECK(same(p.badge, 134, 296, 222, 19));
  CHECK(same(p.total, 369, 296, 91, 19) && same(p.elapsed, 0, 0, 0, 0));
  CHECK(same(p.title, 100, 317, 360, 22));  // 2 px under the mark of the badge, so its line ends over it
  CHECK(same(p.artist, 100, 339, 360, 19));
  CHECK(same(p.bar, 20, 373, 440, 7));
  const int xs[KEYS] = {46, 126, 206, 286, 366};
  for (int i = 0; i < KEYS; ++i) {
    CHECK(p.key_shown[i]);
    CHECK(same(p.keys[i], xs[i], 393, 67, 67));
  }
  // Six entities as a list (design/v5 track D): a row of 29 px each across the glass, between the cards and the band.
  CHECK(p.list && p.shown == 6 && p.cell_h == 29 && kind_at(p, 0, waveshare4b()) == CellKind::ROW);
  CHECK(same(cell_rect(p, 0), 14, 104, 452, 29));
  CHECK(same(cell_rect(p, 5), 14, 249, 452, 29));
  CHECK(cell_rect(p, 5).y + 29 + 7 <= p.band.y);
}

static void test_without_music_4b() {
  const Page p = layout(waveshare4b(), 6, false, ALL_KEYS);
  CHECK(!p.music && !p.weather_shown);
  // The cards in DIGITS_LARGE, 197x203, 20 px apart, in the middle of the width; under them the weekday and the date
  // at the right.
  CHECK(p.large && p.card_pad == 13);
  CHECK(same(p.cards[0], 33, 7, 197, 203));
  CHECK(same(p.cards[1], 250, 7, 197, 203));
  CHECK(same(p.dot, 235, 103, 10, 10));
  CHECK(same(p.date, 7, 217, 459, 26) && p.date_align == Align::RIGHT);
  CHECK(p.list && p.shown == 6 && p.cell_h == 36);
  CHECK(same(cell_rect(p, 0), 14, 256, 452, 36));
  CHECK(same(cell_rect(p, 5), 14, 436, 452, 36));
  // Digits a pixel wider than measured: the same cards, one more pixel each.
  Metrics wider = waveshare4b();
  wider.pair_large = 172;
  const Page wide = layout(wider, 6, false, ALL_KEYS);
  CHECK(wide.large && wide.card_pad == 13 && wide.cards[1].x + wide.cards[1].w <= 473);
  // Much wider digits: DIGITS_LARGE still, held tighter, inside the margin.
  wider.pair_large = 200;
  const Page tight = layout(wider, 6, false, ALL_KEYS);
  CHECK(tight.large && tight.card_pad == 7 && tight.cards[0].x >= 7 && tight.cards[1].x + tight.cards[1].w <= 473);
  // Four entities: two rows of two wide cells.
  const Page four = layout(waveshare4b(), 4, false, ALL_KEYS);
  CHECK(four.list && four.cell_h == 54 && same(cell_rect(four, 3), 14, 418, 452, 54));
  // With the weather: one line of 43 px under the cards, the weather at the left and the date at the right; the
  // cells under it.
  const Page w = layout(waveshare4b(), 6, false, ALL_KEYS, true);
  CHECK(w.weather_shown && !w.weather_stacked && same(w.weather, 14, 217, 452, 43));
  CHECK(same(w.date, 7, 225, 459, 26) && w.date_align == Align::RIGHT);
  CHECK(w.cell_h == 33 && same(cell_rect(w, 0), 14, 273, 452, 33) && same(cell_rect(w, 5), 14, 438, 452, 33));
  // None: no cell.
  CHECK(layout(waveshare4b(), 0, false, ALL_KEYS).shown == 0);
}

static void test_fewer_entities_4b() {
  // The list shares its room among its rows, at most 61 px a row: with the music and the weather, in 452x175 px.
  const Metrics m = waveshare4b();
  const int heights[8] = {0, 61, 61, 58, 43, 35, 29, 25};
  for (int n = 1; n <= 7; ++n) {
    const Page q = layout(m, n, true, ALL_KEYS, true);
    CHECK(q.list && q.shown == n && q.cell_h == heights[n]);
  }
  // As many rows as the height holds, at least a title and 2 px each: 7 with the music, 8 without (the weather's line
  // above), 9 without music nor weather.
  CHECK(layout(m, 9, true, ALL_KEYS, true).shown == 7);
  CHECK(layout(m, 9, false, ALL_KEYS, true).shown == 8);
  CHECK(layout(m, 9, false, ALL_KEYS, false).shown == 9);
  // Every row inside the grid, whatever the number, with the music or without.
  for (int n = 1; n <= MAX_ITEMS; ++n)
    for (bool music : {true, false}) {
      const Page q = layout(m, n, music, ALL_KEYS, true);
      CHECK(q.shown == std::min(n, q.grid.h / (m.title + 2)));
      for (int i = 0; i < q.shown; ++i) {
        const Rect c = cell_rect(q, i);
        CHECK(c.x >= q.grid.x && c.x + c.w <= q.grid.x + q.grid.w && c.y + c.h <= q.grid.y + q.grid.h);
        CHECK(c.h >= m.title + 2);
      }
    }
  // More than nine: as many as nine would show.
  CHECK(layout(m, 12, false, ALL_KEYS, false).shown == 9);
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
    const Rect c = cell_rect(rest, i);
    CHECK(c.y + c.h <= m.height && c.x + c.w <= m.width);
  }
}

static void test_large_glass() {
  // A 10-inch glass, 1280x800: everything inside, the cells wide.
  Metrics m = waveshare4b();
  m.width = 1280, m.height = 800, m.wide_cell = 120;
  const Page p = layout(m, 6, true, ALL_KEYS);
  CHECK(p.header && p.shown == 6 && kind_of(cell_rect(p, 0), m) == CellKind::WIDE);
  CHECK(p.band.x + p.band.w <= 1280 && p.band.y + p.band.h <= 800);
  const Rect last = cell_rect(p, 5);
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
  CHECK(track_text("Evening Drive", "Nova Coast") == "Evening Drive \xC2\xB7 Nova Coast");
  CHECK(track_text("Evening Drive", "") == "Evening Drive");
  CHECK(track_text(nullptr, "Nova Coast") == "Nova Coast");
}

static void test_weather() {
  WeatherLook w = weather_look("partlycloudy");
  CHECK(w.icon == 0xF0595 && w.tint == Tint::AMBER && std::string(w.key) == "weather_partlycloudy");
  CHECK(weather_look("clear-night").tint == Tint::PURPLE);
  CHECK(weather_look("rainy").tint == Tint::BLUE && weather_look("pouring").tint == Tint::BLUE);
  CHECK(weather_look("fog").tint == Tint::GREY && weather_look("exceptional").tint == Tint::RED);
  CHECK(std::string(weather_look("lightning-rainy").key) == "weather_lightning_rainy");
  CHECK(weather_look("unavailable").icon == 0 && weather_look("").icon == 0 && weather_look(nullptr).icon == 0);
}

static void test_own() {
  // An icon of Material Design Icons first ("mdi:sofa"), then a name; either alone; a dash for no name.
  Own o = own_of("mdi:sofa Salon");
  CHECK(o.icon == "sofa" && o.name == "Salon");
  o = own_of("  mdi:ceiling-light   Lampe du salon ");
  CHECK(o.icon == "ceiling-light" && o.name == "Lampe du salon");
  o = own_of("mdi:sofa");
  CHECK(o.icon == "sofa" && o.name.empty());
  o = own_of("Salon");
  CHECK(o.icon.empty() && o.name == "Salon");
  o = own_of("mdi:sofa -");
  CHECK(o.icon == "sofa" && o.name == "-");
  CHECK(own_of(nullptr).icon.empty() && own_of("").name.empty());
  // The icon: the person's when Tessera's set holds it, else Home Assistant's, else the generic one.
  CHECK(icon_for("thermometer", "mdi:sofa Salon") == 0xF04B9);
  CHECK(icon_for("thermometer", "mdi:not-an-icon") == 0xF050F);
  CHECK(icon_for("thermometer", "Salon") == 0xF050F);
  CHECK(icon_for("", "") == ICON_FALLBACK);
  // The name keeps working with an icon in front.
  CHECK(name_for("Salon", "mdi:sofa", true) == "Salon");
  CHECK(name_for("Salon", "mdi:sofa Séjour", true) == "Séjour");
  CHECK(name_for("Salon", "mdi:sofa -", true).empty());
  // Every icon of Tessera's set has a name the table finds.
  CHECK(icon_named("ceiling-light") == 0xF0769 && icon_named("mdi:heat-wave") == 0xF1A45 && icon_named("x") == 0);
}

static void test_value_font() {
  // The largest font that fits the cell, whatever its kind: "20,5 °C" is 122 px wide in VALUE, 87 in HEADLINE, 66 in
  // TITLE on the 4B.
  const Metrics m = waveshare4b();
  const int temp[3] = {122, 87, 66}, long_one[3] = {200, 140, 100};
  // A compact cell of 146x93 (three a row, without music): 96 px for the value, HEADLINE fits; before, TITLE always.
  const Rect compact = {7, 273, 146, 93};
  CHECK(kind_of(compact, m) == CellKind::COMPACT && value_room(compact, CellKind::COMPACT, m) == 96);
  CHECK(value_font(compact, CellKind::COMPACT, temp, true, m) == ValueFont::HEADLINE);
  // Too long for HEADLINE: TITLE; too low for HEADLINE and its name: TITLE.
  CHECK(value_font(compact, CellKind::COMPACT, long_one, true, m) == ValueFont::TITLE);
  CHECK(value_font({7, 168, 150, 43}, CellKind::COMPACT, temp, true, m) == ValueFont::TITLE);
  // A wide cell high enough: VALUE.
  const Rect wide = {7, 371, 226, 102};
  CHECK(value_font(wide, kind_of(wide, m), temp, true, m) == ValueFont::VALUE);
  // A list is one row of fonts: every line shares one size of value. A row of 29 px holds TITLE, of 36 px HEADLINE.
  const Page five = layout(m, 5, false, ALL_KEYS, true);
  CHECK(row_of(five, 0) == 0 && row_of(five, 4) == 0);
  CHECK(value_font({14, 104, 452, 29}, CellKind::ROW, temp, true, m) == ValueFont::TITLE);
  CHECK(value_font({14, 256, 452, 36}, CellKind::ROW, temp, true, m) == ValueFont::HEADLINE);
  CHECK(value_font({14, 256, 452, 61}, CellKind::ROW, temp, true, m) == ValueFont::HEADLINE);  // never VALUE
}

// The bars of Glance Enriched: the scale written after a ';', the zones, the cursor.
static bool near(double a, double b) { return a > b - 1e-9 && a < b + 1e-9; }
static void test_bars() {
  // No scale: no bar, whatever the rules.
  CHECK(!bar_of("mdi:sofa Salon #vert ; >25 #rouge", Hue::BLUE).on);
  CHECK(!bar_of("", Hue::BLUE).on);
  CHECK(!bar_of(nullptr, Hue::BLUE).on);

  // Four zones: blue from 10 to 18, green to 24, amber to 28, red to 30. French or English, any case.
  Bar b = bar_of(" ; 10 bleu 18 vert 24 ambre 28 rouge 30", Hue::BLUE);
  CHECK(b.on && near(b.low, 10) && near(b.high, 30));
  CHECK(b.zones == 4);
  CHECK(b.hue[0] == Hue::BLUE && b.hue[1] == Hue::GREEN && b.hue[2] == Hue::AMBER && b.hue[3] == Hue::RED);
  CHECK(near(b.edge[0], 10) && near(b.edge[1], 18) && near(b.edge[2], 24) && near(b.edge[3], 28) && near(b.edge[4], 30));
  CHECK(zone_at(b, 12) == 0 && zone_at(b, 21.5) == 1 && zone_at(b, 26.8) == 2 && zone_at(b, 29) == 3);
  CHECK(zone_at(b, 18) == 1);  // a limit belongs to the zone it starts
  CHECK(zone_at(b, 5) == 0 && zone_at(b, 40) == 3);  // off the scale: its first and last zones
  CHECK(near(bar_fraction(b, 26.8), 0.84) && near(bar_fraction(b, 5), 0) && near(bar_fraction(b, 40), 1));
  b = bar_of("mdi:water-percent Humidité ; 0 Amber 30 GREEN 60 amber 70 red 100", Hue::BLUE);
  CHECK(b.zones == 4 && b.hue[0] == Hue::AMBER && b.hue[1] == Hue::GREEN && b.hue[2] == Hue::AMBER &&
        b.hue[3] == Hue::RED && near(b.high, 100));
  // Negative and decimal limits; the scale after other rules; the same colour twice is one zone.
  b = bar_of("#vert ; >25 #rouge ; -10 bleu 0 bleu 17,5 vert 35", Hue::BLUE);
  CHECK(b.zones == 2 && near(b.low, -10) && near(b.edge[1], 17.5) && near(b.high, 35));
  // Luminosity: "low..high", one zone in the line's colour handed in (the fallback), or one colour written.
  b = bar_of("mdi:white-balance-sunny Lumière #ambre ; 0..1000", Hue::AMBER);
  CHECK(b.on && b.zones == 1 && b.hue[0] == Hue::AMBER && near(b.edge[0], 0) && near(b.edge[1], 1000));
  b = bar_of("; 0 violet 1000", Hue::BLUE);
  CHECK(b.on && b.zones == 1 && b.hue[0] == Hue::PURPLE);
  // What is no scale: limits that go down, a colour it does not know, an even count, a range upside down.
  CHECK(!bar_of("; 10 bleu 30 vert 20", Hue::BLUE).on);
  CHECK(!bar_of("; 10 cyan 30", Hue::BLUE).on);
  CHECK(!bar_of("; 10 bleu 18 vert", Hue::BLUE).on);
  CHECK(!bar_of("; 30..10", Hue::BLUE).on);
  CHECK(!bar_of("; 10..", Hue::BLUE).on);
  CHECK(!bar_of("; inactif H", Hue::BLUE).on);
  // A scale is no rule of colour (colours_for) and no hiding rule.
  CHECK(!colours_for("#vert ; 10 bleu 18 vert 30", "12", "").hidden);
  CHECK(colours_for("#vert ; 10 bleu 18 vert 30", "12", "").text == Hue::GREEN);
  // More zones than MAX_ZONES: the rest of the scale joins the last.
  b = bar_of("; 0 bleu 10 vert 20 ambre 30 rouge 40 violet 50 blanc 60 bleu 100", Hue::BLUE);
  CHECK(b.zones == MAX_ZONES && near(b.edge[MAX_ZONES], 100) && b.hue[4] == Hue::PURPLE);
  // The longest example of the README fits a line of the option (64 characters).
  CHECK(std::strlen("Salon = mdi:sofa Salon ; 10 bleu 18 vert 24 ambre 28 rouge 30") <= 64);
}

static void test_typography() {
  // The number large, the unit small (design/v6); a time, a text or a number before more digits stays whole.
  ValueParts v = split_value("20,5 °C");
  CHECK(v.number == "20,5" && v.unit == "\xC2\xB0" "C");
  v = split_value("38,4 %");
  CHECK(v.number == "38,4" && v.unit == "%");
  v = split_value("-0,1 °C");
  CHECK(v.number == "-0,1" && v.unit == "\xC2\xB0" "C");
  v = split_value("1043 W");
  CHECK(v.number == "1043" && v.unit == "W");
  v = split_value("12");
  CHECK(v.number == "12" && v.unit.empty());
  CHECK(split_value("16:00").number == "16:00" && split_value("16:00").unit.empty());
  CHECK(split_value("Demain 09:30").number == "Demain 09:30");
  CHECK(split_value("\xC3\x80 jour").number == "\xC3\x80 jour");
  CHECK(split_value("mer. 9 14:00").unit.empty());
  CHECK(split_value(nullptr).number.empty());
  // Capitals, accents included: "Humidité" -> "HUMIDITÉ", "Kiné · Dr Martin" -> "KINÉ · DR MARTIN", "œ" -> "Œ".
  CHECK(capitals("Humidit\xC3\xA9") == "HUMIDIT\xC3\x89");
  CHECK(capitals("Kin\xC3\xA9 \xC2\xB7 Dr Martin") == "KIN\xC3\x89 \xC2\xB7 DR MARTIN");
  CHECK(capitals("c\xC5\x93ur") == "C\xC5\x92UR");
  CHECK(capitals("Plut\xC3\xB4t Caustique") == "PLUT\xC3\x94T CAUSTIQUE");
  CHECK(capitals(nullptr).empty());
}

static void test_names() {
  // Home Assistant's name, the person's own instead, a dash for none, and none at all when the names are off.
  CHECK(name_for("Salon", "", true) == "Salon");
  CHECK(name_for("Salon", nullptr, true) == "Salon");
  CHECK(name_for("Salon", "Living", true) == "Living");
  CHECK(name_for("Salon", "  Séjour ", true) == "Séjour");
  CHECK(name_for("Salon", "-", true).empty());
  CHECK(name_for("Salon", " - ", true).empty());
  CHECK(name_for("Salon", "   ", true) == "Salon");
  CHECK(name_for("Salon", "Living", false).empty());
  CHECK(name_for(nullptr, "", true).empty());
}

static void test_clock() {
  ClockParts c = clock_parts("21:47");
  CHECK(c.hours == "21" && c.minutes == "47" && c.suffix.empty());
  c = clock_parts("9:47 PM");
  CHECK(c.hours == "9" && c.minutes == "47" && c.suffix == "PM");
  c = clock_parts("--");
  CHECK(c.hours == "--" && c.minutes.empty());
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

static void test_colours() {
  CHECK(hue_of("amber", Hue::WHITE) == Hue::AMBER);
  CHECK(hue_of("white", Hue::AMBER) == Hue::WHITE);
  CHECK(hue_of("blue", Hue::AMBER) == Hue::BLUE);
  CHECK(hue_of("green", Hue::AMBER) == Hue::GREEN);
  CHECK(hue_of("purple", Hue::AMBER) == Hue::PURPLE);
  CHECK(hue_of("red", Hue::AMBER) == Hue::RED);
  // A value the person never set, or one an older or newer manifest wrote: the option's default.
  CHECK(hue_of("", Hue::AMBER) == Hue::AMBER);
  CHECK(hue_of(nullptr, Hue::WHITE) == Hue::WHITE);
  CHECK(hue_of("pink", Hue::WHITE) == Hue::WHITE);
  CHECK(ground_of("card") == Ground::CARD);
  CHECK(ground_of("raised") == Ground::RAISED);
  CHECK(ground_of("blue") == Ground::BLUE);
  CHECK(ground_of("amber") == Ground::AMBER);
  CHECK(ground_of("none") == Ground::NONE);
  CHECK(ground_of("") == Ground::CARD);
  CHECK(ground_of(nullptr) == Ground::CARD);
  CHECK(ground_of("glass") == Ground::CARD);
}

static void test_cell_colours() {
  // The colours come last, after '#', and leave the icon and the name as they were.
  Own o = own_of("mdi:sofa Salon #ambre/bleu");
  CHECK(o.icon == "sofa" && o.name == "Salon" && o.colour == "ambre/bleu");
  o = own_of("Porte d'entrée #rouge");
  CHECK(o.icon.empty() && o.name == "Porte d'entrée" && o.colour == "rouge");
  o = own_of("#/aucun");
  CHECK(o.icon.empty() && o.name.empty() && o.colour == "/aucun");
  o = own_of("mdi:sofa #vert");
  CHECK(o.icon == "sofa" && o.name.empty() && o.colour == "vert");
  o = own_of("- #bleu");
  CHECK(o.name == "-" && o.colour == "bleu");
  // A '#' inside a name is part of it.
  o = own_of("Chambre #2 Max");
  CHECK(o.name == "Chambre #2 Max" && o.colour.empty());
  o = own_of("Box#ambre");
  CHECK(o.name == "Box#ambre" && o.colour.empty());
  CHECK(name_for("Salon HA", "mdi:sofa Séjour #ambre", true) == "Séjour");
  CHECK(name_for("Salon HA", "#ambre", true) == "Salon HA");
  CHECK(icon_for("thermometer", "mdi:sofa #ambre") == icon_for("sofa", ""));
  // The words, French or English, any case.
  CellColours c = cell_colours("mdi:sofa Salon #ambre/bleu");
  CHECK(c.has_text && c.text == Hue::AMBER && c.has_ground && c.ground == Ground::BLUE);
  c = cell_colours("#Red/None");
  CHECK(c.text == Hue::RED && c.ground == Ground::NONE);
  c = cell_colours("#vert");
  CHECK(c.has_text && c.text == Hue::GREEN && !c.has_ground);
  c = cell_colours("#/gris");
  CHECK(!c.has_text && c.has_ground && c.ground == Ground::RAISED);
  c = cell_colours("#blanc/carte");
  CHECK(c.text == Hue::WHITE && c.ground == Ground::CARD);
  // None written, or words it does not know: the options hold.
  c = cell_colours("mdi:sofa Salon");
  CHECK(!c.has_text && !c.has_ground);
  c = cell_colours("#blanc/vert");
  CHECK(c.text == Hue::WHITE && c.has_ground && c.ground == Ground::GREEN);
  c = cell_colours("#/Purple");
  CHECK(c.has_ground && c.ground == Ground::PURPLE);
  c = cell_colours("#ambre/rouge");
  CHECK(c.text == Hue::AMBER && c.ground == Ground::RED);
  CHECK(ground_of("green") == Ground::GREEN && ground_of("purple") == Ground::PURPLE && ground_of("red") == Ground::RED);
  c = cell_colours("#rose/verre");
  CHECK(!c.has_text && !c.has_ground);
  c = cell_colours(nullptr);
  CHECK(!c.has_text && !c.has_ground);
}

static void test_arrange() {
  const char *labels[] = {"Requêtes DNS", "Requêtes DNS bloquées", "Salon", "Cuisine", "Core", "OS"};
  // No line: Home Assistant's order.
  Arrangement a = arrange(labels, 6, nullptr, 0);
  CHECK(a.count == 6 && a.from[0] == 0 && a.from[5] == 5 && a.line[0] == -1);
  // Lines move the tiles first, in their order; the rest follow in Home Assistant's order.
  const char *lines[] = {"salon = mdi:sofa Séjour #amber/blue", "OS", "4"};
  a = arrange(labels, 6, lines, 3);
  CHECK(a.count == 6);
  CHECK(a.from[0] == 2 && a.line[0] == 0);
  CHECK(a.from[1] == 5 && a.line[1] == 1);
  CHECK(a.from[2] == 3 && a.line[2] == 2);
  CHECK(a.from[3] == 0 && a.from[4] == 1 && a.from[5] == 4 && a.line[3] == -1);
  CHECK(std::string(own_part(lines[0])) == "mdi:sofa Séjour #amber/blue");
  CHECK(std::string(own_part(lines[1])).empty());
  // The whole name before a beginning: "Requêtes DNS" is the first, "Requêtes DNS b" the second.
  const char *dns[] = {"Requêtes DNS b = Bloquées", "requêtes dns = Toutes"};
  a = arrange(labels, 6, dns, 2);
  CHECK(a.from[0] == 1 && a.from[1] == 0);
  // A beginning takes the first entity not yet placed; a name used twice places it once.
  const char *twice[] = {"Requêtes", "Requêtes", "Salon", "salon"};
  a = arrange(labels, 6, twice, 4);
  CHECK(a.from[0] == 0 && a.from[1] == 1 && a.from[2] == 2 && a.line[2] == 2 && a.from[3] == 3 && a.line[3] == -1);
  // Lines that name nothing are left out; numbers out of range too.
  const char *wrong[] = {"Garage = #red", "9", "", "= mdi:sofa", "0"};
  a = arrange(labels, 6, wrong, 5);
  CHECK(a.count == 6 && a.from[0] == 0 && a.line[0] == -1);
  // Fewer entities than lines.
  a = arrange(labels, 2, lines, 3);
  CHECK(a.count == 2 && a.from[0] == 0 && a.from[1] == 1);
  CHECK(own_part(nullptr)[0] == 0);
  // A part of the name, when no name is or starts with it: "Core" for "Home Assistant Core".
  const char *ha[] = {"Home Assistant Core", "Home Assistant Supervisor", "Home Assistant OS", "Core temp"};
  const char *parts[] = {"OS", "supervisor", "Core"};
  a = arrange(ha, 4, parts, 3);
  CHECK(a.from[0] == 2 && a.from[1] == 1 && a.from[2] == 3 && a.from[3] == 0);  // "Core temp" starts with "Core"

}

static void test_rules() {
  // The rules leave the icon, the name and the colours of the line as they were.
  Own o = own_of("mdi:sofa Salon #ambre ; >25 #rouge ; <18 #bleu");
  CHECK(o.icon == "sofa" && o.name == "Salon" && o.colour == "ambre");
  CHECK(name_for("HA", "mdi:sofa Salon ; >25 #rouge", true) == "Salon");
  // Numbers: thresholds on the value's first number, a comma or a point.
  const char *salon = "mdi:sofa Salon #ambre ; >25 #rouge ; <18 #bleu";
  CellColours c = colours_for(salon, "26,5 °C", "");
  CHECK(c.has_text && c.text == Hue::RED && !c.has_ground);
  c = colours_for(salon, "17.9 °C", "");
  CHECK(c.text == Hue::BLUE);
  c = colours_for(salon, "21 °C", "");
  CHECK(c.text == Hue::AMBER);
  c = colours_for(salon, "25 °C", "");
  CHECK(c.text == Hue::AMBER);  // not over 25
  c = colours_for("#blanc ; >=25 #rouge ; <=-2 #bleu/bleu", "25,0 °C", "");
  CHECK(c.text == Hue::RED);
  c = colours_for("#blanc ; >=25 #rouge ; <=-2 #bleu/bleu", "-3,5 °C", "");
  CHECK(c.text == Hue::BLUE && c.ground == Ground::BLUE);
  // A value without a number never meets a threshold.
  c = colours_for(salon, "-", "");
  CHECK(c.text == Hue::AMBER);
  c = colours_for("#blanc ; <10 #rouge", "Indisponible", "");
  CHECK(c.text == Hue::WHITE);
  // The first rule that holds wins; a rule's colours replace the line's part by part.
  c = colours_for("#vert/carte ; >0 #rouge ; >10 #bleu/bleu", "54 %", "");
  CHECK(c.text == Hue::RED && c.ground == Ground::CARD);
  // Active, inactive, alert: the tone. An update available is "on".
  const char *update = "mdi:package-up Core #blanc/carte ; actif #blanc/rouge";
  c = colours_for(update, "Mise à jour disponible", "on");
  CHECK(c.text == Hue::WHITE && c.ground == Ground::RED);
  c = colours_for(update, "À jour", "");
  CHECK(c.ground == Ground::CARD);
  c = colours_for("; inactif #/aucun", "Éteinte", "");
  CHECK(c.has_ground && c.ground == Ground::NONE && !c.has_text);
  c = colours_for("; Alert #blanc/rouge", "Détecté", "alert");
  CHECK(c.text == Hue::WHITE && c.ground == Ground::RED);
  c = colours_for("; alerte #blanc/rouge", "Détecté", "on");
  CHECK(!c.has_text && !c.has_ground);
  // A text, any case.
  c = colours_for("; =terminé #vert/vert", "Terminé", "");
  CHECK(c.text == Hue::GREEN && c.ground == Ground::GREEN);
  c = colours_for("; =Mise à jour disponible #rouge", "mise à jour disponible", "on");
  CHECK(c.text == Hue::RED);
  // Rules that cannot be read are left out.
  c = colours_for("#ambre ; >25 ; trop chaud #rouge ; >x #bleu ; >25 #rose", "30 °C", "");
  CHECK(c.text == Hue::AMBER);
  c = colours_for(nullptr, "30", "on");
  CHECK(!c.has_text && !c.has_ground);
  double n = 0;
  CHECK(number_of("21,5 °C", n) && n > 21.49 && n < 21.51);
  CHECK(number_of(" -3", n) && n < -2.99 && !number_of("°C", n) && !number_of("-", n) && !number_of(nullptr, n));
}

static void test_hide() {
  // H, masquer or hide, any case: the tile leaves the glass while the rule holds; its colours stay otherwise.
  const char *core = "mdi:package-up Core #blanc/rouge ; inactif H";
  CellColours c = colours_for(core, "Mise à jour disponible", "on");
  CHECK(!c.hidden && c.text == Hue::WHITE && c.ground == Ground::RED);
  c = colours_for(core, "À jour", "");
  CHECK(c.hidden);
  CHECK(colours_for("; inactif h", "À jour", "").hidden);
  CHECK(colours_for("; inactive hide", "Off", "").hidden);
  CHECK(colours_for("; <10 masquer", "3 °C", "").hidden && !colours_for("; <10 masquer", "12 °C", "").hidden);
  CHECK(colours_for("; =Aucun RDV H", "aucun rdv", "").hidden);
  // The first rule that holds wins: colours before H, or H before colours.
  CHECK(!colours_for("; >25 #rouge ; >20 H", "30 °C", "").hidden);
  CHECK(colours_for("; >20 H ; >25 #rouge", "30 °C", "").hidden);
  // H without a condition, or another last word, is no rule.
  CHECK(!colours_for("; H", "x", "on").hidden && !colours_for("; inactif hop", "x", "").hidden);
  // The tiles left on the glass keep their order.
  const char *labels[] = {"Home Assistant Core", "Salon", "Home Assistant OS", "Porte"};
  const char *values[] = {"À jour", "21 °C", "Mise à jour disponible", "Fermée"};
  const char *tones[] = {"", "", "on", ""};
  const char *lines[] = {"Core = #blanc/rouge ; inactif H", "OS = #blanc/rouge ; inactif H", "Salon", "Porte"};
  const Arrangement all = arrange(labels, 4, lines, 4);
  CHECK(all.count == 4 && all.from[0] == 0 && all.from[1] == 2);
  const Arrangement shown = visible_only(all, values, tones, lines);
  CHECK(shown.count == 3 && shown.from[0] == 2 && shown.line[0] == 1 && shown.from[1] == 1 && shown.from[2] == 3);
  // All hidden: none left.
  const char *quiet[] = {"", "", "", ""};
  const char *all_h[] = {"1 = ; inactif H", "2 = ; inactif H", "3 = ; inactif H", "4 = ; inactif H"};
  CHECK(visible_only(arrange(labels, 4, all_h, 4), values, quiet, all_h).count == 0);
}

static void test_extra_places() {
  // Places 1 to 6 always; 7 to 9 only while active or in alert.
  const char *labels[] = {"A", "B", "C", "D", "E", "F", "Core", "Supervisor", "OS"};
  const char *values[] = {"1", "2", "3", "4", "5", "6", "Mise à jour disponible", "À jour", "Mise à jour disponible"};
  const char *calm[] = {"", "", "", "", "", "", "", "", ""};
  const char *some[] = {"", "on", "", "", "", "", "on", "", "alert"};
  const Arrangement all = arrange(labels, 9, nullptr, 0);
  Arrangement v = visible_only(all, values, calm, nullptr);
  CHECK(v.count == 6 && v.from[5] == 5);
  v = visible_only(all, values, some, nullptr);
  CHECK(v.count == 8 && v.from[6] == 6 && v.from[7] == 8);
  // A rule H in the first six frees its place, which stays free: 7 to 9 still need to be active.
  const char *lines[] = {"A = ; <2 H"};
  v = visible_only(arrange(labels, 9, lines, 1), values, calm, lines);
  CHECK(v.count == 5);
  v = visible_only(arrange(labels, 9, lines, 1), values, some, lines);
  CHECK(v.count == 7 && v.from[5] == 6 && v.from[6] == 8);
  // Moved into the first six, an entity shows whatever its state; moved out, it waits to be active.
  const char *first[] = {"Supervisor", "OS"};
  v = visible_only(arrange(labels, 9, first, 2), values, calm, first);
  CHECK(v.count == 6 && v.from[0] == 7 && v.from[1] == 8 && v.from[5] == 3);
}

int main() {
  test_extra_places();
  test_hide();
  test_rules();
  test_arrange();
  test_cell_colours();
  test_colours();
  test_playing_4b();
  test_without_music_4b();
  test_fewer_entities_4b();
  test_keys();
  test_small_glass();
  test_large_glass();
  test_state();
  test_names();
  test_typography();
  test_bars();
  test_value_font();
  test_own();
  test_weather();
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
