#include "veille.h"
#include "icons.h"
#include "veille_logic.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

namespace esphome::glance_enriched {

using tessera::Font;
using tessera::Tone;
namespace ui = tessera::ui;

// =====================================================================================================================
// The page: one step of its own (plugin API 0.14), drawn as design/v1 track A "Bandeau" for the Waveshare
// ESP32-S3-Touch-LCD-4B (480x480), and laid out in proportion on any other glass (veille_logic.h, layout()).
//
// Its entity is the sensor of homeassistant/packages/tessera_veille.yaml. A saver reads one entity only, so the sensor
// carries everything: the entities the person picked (by the label "Tessera veille"), as four lists of the same
// length, `labels`, `values`, `icons` and `tones`; and the Spotify player it follows, in `player` and the `media_*`
// attributes.
//
// While the player plays or pauses: the time and the date at the top, the weather on one line beside them, up to six
// entities in rows that follow their number (veille_logic.h, place_grid), and the band of the music at the bottom (the title and the artist, where the track stands, five keys that work without
// waking the screen). Otherwise: the time in large digits and the entities over the rest of the glass.
//
// The time stands on two flip cards, as Tessera's flip_clock draws it (design/v2): the hours and the minutes each on a
// card, a black hinge across its middle, and a dot between the cards, lit in the even seconds. The digits and the dot
// take the colour of the option `clock_colour`, a role of the theme (role_of).
//
// The cover: a step of its own may show Home Assistant's pictures of its own entity, and a picture Home Assistant
// serves under /api/image_proxy/ is one. Spotify's own (/api/media_player_proxy/...) is not, so the package of
// homeassistant/ copies it into the template image `image.tessera_veille_pochette`, and the sensor sends that image's
// token in two halves (`cover_a`, `cover_b`). The saver builds the address (cover_address) with a mark of the track,
// so a new track is a new address. Without it (no player, no cover, a board without pictures) the place shows the mark
// of the music.
// =====================================================================================================================

// Icons of Tessera's set.
constexpr uint32_t ICON_PLAY = 0xF040A, ICON_PAUSE = 0xF03E4, ICON_NEXT = 0xF04AD, ICON_PREVIOUS = 0xF04AE,
                   ICON_VOLUME_UP = 0xF075D, ICON_VOLUME_DOWN = 0xF075E, ICON_MUTED = 0xF0581, ICON_SPOTIFY = 0xF04C7,
                   ICON_MUSIC = 0xF075A;

// A colour of the options `clock_colour` and `text_colour` (veille_logic.h, hue_of), as a role of the theme and a
// tone (red is the alert's tone, the only red a saver may take). Never a colour as a number.
struct ClockColour {
  theme::Role role = theme::MARK_AMBER;
  Tone tone = Tone::NORMAL;
};
static ClockColour role_of(Hue hue) {
  switch (hue) {
    case Hue::WHITE: return {theme::INK, Tone::NORMAL};
    case Hue::BLUE: return {theme::ACCENT, Tone::NORMAL};
    case Hue::GREEN: return {theme::MARK_GREEN, Tone::NORMAL};
    case Hue::PURPLE: return {theme::MARK_PURPLE, Tone::NORMAL};
    case Hue::RED: return {theme::INK, Tone::ALERT};
    case Hue::AMBER: break;
  }
  return {theme::MARK_AMBER, Tone::NORMAL};
}

// The ground of the entities' tiles (option `tile_colour`, veille_logic.h, ground_of): roles of the dark look a saver
// is drawn in, each dark enough for the light words over it. NONE leaves the tile clear on the black glass.
// The theme has no dark green, purple or red tint: those grounds are its marks (MARK_GREEN, MARK_PURPLE, BAUHAUS_RED)
// at GROUND_TINT over the black glass, dark enough for the light words over them (ground_opa).
static theme::Role ground_role(Ground ground) {
  switch (ground) {
    case Ground::RAISED: return theme::RAISED;
    case Ground::BLUE: return theme::ACCENT_TINT;
    case Ground::AMBER: return theme::AMBER_TRACK;
    case Ground::GREEN: return theme::MARK_GREEN;
    case Ground::PURPLE: return theme::MARK_PURPLE;
    case Ground::RED: return theme::BAUHAUS_RED;
    case Ground::CARD:
    case Ground::NONE: break;
  }
  return theme::CARD;
}
constexpr lv_opa_t GROUND_TINT = LV_OPA_30;
static lv_opa_t ground_opa(Ground ground) {
  switch (ground) {
    case Ground::NONE: return LV_OPA_TRANSP;
    case Ground::GREEN:
    case Ground::PURPLE:
    case Ground::RED: return GROUND_TINT;
    default: return LV_OPA_COVER;
  }
}

class PageSaver : public tessera::Saver {
 public:
  explicit PageSaver(tessera::Plugin *plugin) : plugin_(plugin) {}

  void show(const tessera::SaverContext &c) override {
    colours_ = c.options["colours"] | true;
    // The names under the values: on or off; and the list `tiles`, the order of the tiles with each one's own icon,
    // name and colours (veille_logic.h, arrange). The options are gone after show(): copy them.
    names_ = c.options["names"] | true;
    JsonArrayConst tiles = c.options["tiles"];
    line_count_ = 0;
    if (!tiles.isNull())
      for (JsonVariantConst v : tiles) {
        if (line_count_ >= MAX_ITEMS) break;
        std::snprintf(lines_[line_count_], sizeof(lines_[0]), "%s", v | "");
        ++line_count_;
      }
    // The volume keys show whenever the player has a volume (the option `volume` went in 0.2.5, for date_colour:
    // a saver has 12 options at most).
    // The tiles' ground and words (group Colours): by default the card, the value in INK and the name in MUTED.
    ground_ = ground_of(c.options["tile_colour"] | "none");
    text_hue_ = hue_of(c.options["text_colour"] | "white", Hue::WHITE);
    metrics_ = metrics_of(c.width, c.height);
    const Metrics &m = metrics_;

    // The header: two flip cards, each with its digits and the hinge over them (a child made after the digits lies
    // over them), the dot between the cards, and AM or PM of a 12-hour clock at the foot of the minutes' card.
    const ClockColour colour = role_of(hue_of(c.options["clock_colour"] | "white", Hue::WHITE));
    for (int i = 0; i < 2; ++i) {
      cards_[i] = ui::block(c.parent, theme::CARD);
      lv_obj_set_style_radius(cards_[i], m.small, 0);
      digits_[i] = ui::label(cards_[i], Font::DIGITS, colour.role);
      ui::set_tone(digits_[i], colour.tone, colour.role);
      lv_obj_set_style_text_align(digits_[i], LV_TEXT_ALIGN_CENTER, 0);
      hinges_[i] = ui::block(cards_[i], theme::CAMERA_PAGE);  // black in both looks, as flip_clock's
      lv_obj_set_style_radius(hinges_[i], 0, 0);
    }
    dot_ = ui::block(c.parent, colour.role);
    ui::set_fill(dot_, colour.tone, colour.role);
    lv_obj_set_style_radius(dot_, LV_RADIUS_CIRCLE, 0);
    suffix_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_style_text_align(suffix_, LV_TEXT_ALIGN_RIGHT, 0);
    // The weekday in small capitals (BODY, SUBTLE, spaced), the date beside or under it (BODY_LARGE, INK): design/v6.
    weekday_ = ui::label(c.parent, Font::BODY, theme::SUBTLE);
    lv_obj_set_style_text_align(weekday_, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_style_text_letter_space(weekday_, spacing(), 0);
    // The weekday and the date (option date_colour): white by default, the weekday in SUBTLE and the date in INK;
    // else both in the person's colour, with the music beside the time and without under the large time.
    const Hue date_hue = hue_of(c.options["date_colour"] | "white", Hue::WHITE);
    const ClockColour date_colour = role_of(date_hue);
    date_ = ui::label(c.parent, Font::BODY_LARGE, theme::INK);
    if (date_hue != Hue::WHITE) {
      ui::set_tone(weekday_, date_colour.tone, date_colour.role);
      ui::set_tone(date_, date_colour.tone, date_colour.role);
    }
    // The weather: its icon in the colour of its state, its temperature, its short words (without the music only).
    weather_icon_ = ui::label(c.parent, Font::ICON, theme::INK);
    lv_obj_set_style_text_align(weather_icon_, LV_TEXT_ALIGN_CENTER, 0);
    // The temperature as a number and its unit, "20,5" large and "°C" small on one base line; the words in small
    // capitals on that line too (design/v6).
    weather_temp_ = ui::label(c.parent, Font::HEADLINE, theme::INK);
    weather_unit_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    weather_words_ = ui::label(c.parent, Font::BODY, theme::SUBTLE);
    lv_obj_set_style_text_letter_space(weather_words_, spacing(), 0);

    // The cells of the entities: a card, the icon, the value and the name.
    for (auto &cell : cells_) {
      cell.box = ui::block(c.parent, ground_role(ground_));
      lv_obj_set_style_radius(cell.box, m.small, 0);
      lv_obj_set_style_bg_opa(cell.box, ground_opa(ground_), 0);
      cell.disc = ui::block(cell.box, theme::TRACK);
      lv_obj_set_style_radius(cell.disc, LV_RADIUS_CIRCLE, 0);
      cell.icon = ui::label(cell.box, Font::ICON_SMALL, theme::MUTED);  // moves into the disc for a wide cell
      lv_obj_set_style_text_align(cell.icon, LV_TEXT_ALIGN_CENTER, 0);
      cell.value = ui::label(cell.box, Font::TITLE, theme::INK);
      cell.unit = ui::label(cell.box, Font::BODY, theme::MUTED);  // the unit of a row's value, small (design/v6)
      lv_obj_add_flag(cell.unit, LV_OBJ_FLAG_HIDDEN);
      cell.name = ui::label(cell.box, Font::BODY, theme::MUTED);
      // The bar of a row (Glance Enriched, veille_logic.h, bar_of): its two round ends under the zones, the zones, the
      // cursor over them. Shown only in a row whose line writes a scale.
      for (auto &end : cell.ends) {
        end = ui::block(cell.box, theme::TRACK);
        lv_obj_set_style_radius(end, LV_RADIUS_CIRCLE, 0);
        lv_obj_add_flag(end, LV_OBJ_FLAG_HIDDEN);
      }
      for (auto &zone : cell.zones) {
        zone = ui::block(cell.box, theme::TRACK);
        lv_obj_set_style_radius(zone, 0, 0);
        lv_obj_add_flag(zone, LV_OBJ_FLAG_HIDDEN);
      }
      cell.knob = ui::block(cell.box, theme::INK);
      lv_obj_set_style_radius(cell.knob, LV_RADIUS_CIRCLE, 0);
      lv_obj_set_style_border_color(cell.knob, ui::color(theme::CAMERA_PAGE), 0);  // black in both looks
      lv_obj_set_style_border_width(cell.knob, std::max(1, ui::px(2)), 0);
      lv_obj_add_flag(cell.knob, LV_OBJ_FLAG_HIDDEN);
      lv_obj_add_flag(cell.box, LV_OBJ_FLAG_HIDDEN);
    }
    // What the page says while it has no entity to show.
    message_ = ui::text(c.parent, Font::BODY_LARGE, theme::MUTED);
    lv_obj_set_style_text_align(message_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_flag(message_, LV_OBJ_FLAG_HIDDEN);

    // The band of the music.
    band_ = ui::block(c.parent, theme::CARD);
    lv_obj_set_style_radius(band_, m.gap, 0);
    cover_ = ui::block(band_, theme::RAISED);
    lv_obj_set_style_radius(cover_, m.one * 3 / 2, 0);
    cover_icon_ = ui::label(cover_, Font::ICON, theme::MUTED);
    lv_obj_set_style_text_align(cover_icon_, LV_TEXT_ALIGN_CENTER, 0);
    ui::set_text(cover_icon_, ui::icon(ICON_MUSIC));
    // The cover over the mark of the music, on a board that shows pictures: no block of its own, so the mark stays
    // until the picture is there.
    if (ui::pictures()) cover_picture_ = ui::picture(cover_, tessera::Placeholder::NONE);
    badge_icon_ = ui::label(band_, Font::ICON_SMALL, theme::MUTED);
    // The badge in small capitals with the artist ("SPOTIFY · ARTIST"), the title under it on up to two lines.
    badge_ = ui::label(band_, Font::BODY, theme::SUBTLE);
    lv_obj_set_style_text_letter_space(badge_, spacing(), 0);
    title_ = ui::text(band_, Font::TITLE, theme::INK);
    artist_ = ui::label(band_, Font::BODY, theme::MUTED);
    lv_obj_add_flag(artist_, LV_OBJ_FLAG_HIDDEN);  // in the badge since 0.4.2
    elapsed_ = ui::label(band_, Font::BODY, theme::MUTED);
    lv_obj_set_style_text_align(elapsed_, LV_TEXT_ALIGN_RIGHT, 0);
    total_ = ui::label(band_, Font::BODY, theme::MUTED);
    lv_obj_set_style_text_align(total_, LV_TEXT_ALIGN_RIGHT, 0);
    bar_ = ui::block(band_, theme::TRACK);
    fill_ = ui::block(bar_, theme::ACCENT);
    lv_obj_add_flag(fill_, LV_OBJ_FLAG_HIDDEN);
    // The keys: round, an icon in each; play and pause in the accent.
    for (int i = 0; i < KEYS; ++i) {
      lv_obj_t *k = ui::block(band_, i == PLAY_PAUSE ? theme::ACCENT : theme::RAISED);
      lv_obj_set_style_radius(k, LV_RADIUS_CIRCLE, 0);
      lv_obj_t *icon = ui::label(k, Font::ICON, i == PLAY_PAUSE ? theme::ON_ACCENT : theme::INK);
      lv_obj_set_style_text_align(icon, LV_TEXT_ALIGN_CENTER, 0);
      lv_obj_add_flag(k, LV_OBJ_FLAG_HIDDEN);
      ui::takes_taps(k);
      keys_[i] = k;
    }
    place(false, 0);
  }

  void on_state(JsonObjectConst data) override {
    JsonObjectConst a = data["attributes"];

    // The music.
    std::snprintf(player_, sizeof(player_), "%s", a["player"] | "");
    const char *state = a["media_state"] | "";
    playing_ = std::strcmp(state, "playing") == 0;
    muted_ = a["media_muted"] | false;
    features_ = a["media_features"] | 0u;
    duration_ = a["media_duration"] | 0.0f;
    position_ = a["media_position"] | 0.0f;
    position_at_ = static_cast<uint32_t>(a["media_position_at"] | 0.0);
    const bool music = music_shown(state, player_);
    // The times beside the bar take the width of the longest they may write: an hour long track needs more.
    const int times = ui::text_width(widest_time(duration_), Font::BODY);

    // The weather: [its state, its temperature, its humidity, its wind] in the attribute `weather` (the page draws the
    // first two), from the weather entity of the package.
    JsonArrayConst weather = a["weather"];
    std::snprintf(weather_state_, sizeof(weather_state_), "%s", weather.isNull() ? "" : (weather[0] | ""));
    std::snprintf(weather_temperature_, sizeof(weather_temperature_), "%s", weather.isNull() ? "" : (weather[1] | ""));
    const bool has_weather = weather_look(weather_state_).icon != 0 && weather_temperature_[0];

    // The entities.
    JsonArrayConst labels = a["labels"], values = a["values"], icons = a["icons"], tones = a["tones"];
    const int entities = labels.isNull() ? 0 : std::min<int>(labels.size(), MAX_ITEMS);
    // The tiles in the order of the list `tiles`, each with the own part of its line ("= mdi:sofa Salon #amber"),
    // without those a rule hides ("; inactif H", visible_only): the page is laid out for the tiles left.
    const char *names[MAX_ITEMS] = {};
    const char *texts[MAX_ITEMS] = {};
    const char *moods[MAX_ITEMS] = {};
    const char *lines[MAX_ITEMS] = {};
    for (int k = 0; k < entities; ++k) {
      names[k] = labels[k] | "";
      texts[k] = values[k] | "";
      moods[k] = tones[k] | "";
    }
    for (int j = 0; j < line_count_; ++j) lines[j] = lines_[j];
    const Arrangement order = visible_only(arrange(names, entities, lines, line_count_), texts, moods, lines);
    const int n = order.count;
    bool keys[KEYS];
    keys_of(features_, true, keys);
    // Laid out again when the tiles left change in number, or the entities come or go (the message without any).
    const bool entities_changed = (entities == 0) != (entity_count_ == 0);
    entity_count_ = entities;
    if (music != music_ || n != count_ || entities_changed || times != metrics_.times || has_weather != weather_ ||
        std::memcmp(keys, keys_wanted_, sizeof(keys)) != 0) {
      std::memcpy(keys_wanted_, keys, sizeof(keys));
      metrics_.times = times;
      weather_ = has_weather;
      place(music, n);
    }
    paint_weather();
    // First the font of each value (the largest that fits its cell, value_font), then the smallest of a row for every
    // cell of that row, so the values of a row share one size.
    const int shown = std::min(page_.shown, order.count);
    ValueFont fonts[MAX_ITEMS] = {};
    ValueFont row_font[3] = {ValueFont::VALUE, ValueFont::VALUE, ValueFont::VALUE};
    for (int i = 0; i < shown; ++i) {
      const int k = order.from[i];
      std::snprintf(own_names_[i], sizeof(own_names_[i]), "%s",
                    order.line[i] >= 0 ? own_part(lines_[order.line[i]]) : "");
      const char *value = values[k] | "";
      const Rect r = cell_rect(page_, i);
      // In a row of the list the number in the row's font and the unit small after it (design/v6).
      const ValueParts parts = kind_at(page_, i, metrics_) == CellKind::ROW ? split_value(value) : ValueParts{value, ""};
      const int tail = parts.unit.empty() ? 0 : metrics_.one / 2 + ui::text_width(parts.unit, Font::BODY);
      const int widths[3] = {ui::text_width(parts.number, Font::VALUE) + tail,
                             ui::text_width(parts.number, Font::HEADLINE) + tail,
                             ui::text_width(parts.number, Font::TITLE) + tail};
      fonts[i] = value_font(r, kind_at(page_, i, metrics_), widths, !name_for(names[k], own_names_[i], names_).empty(),
                            metrics_);
      ValueFont &rf = row_font[row_of(page_, i)];
      if (fonts[i] > rf) rf = fonts[i];
    }
    // The bars (Glance Enriched): each row's scale, and the columns the rows with a bar share, so their bars start and
    // end at the same places: as wide as the widest name and the widest value of those rows.
    bar_name_w_ = bar_value_w_ = 0;
    for (int i = 0; i < shown; ++i) {
      const int k = order.from[i];
      const CellColours line = cell_colours(own_names_[i]);
      bars_[i] = kind_at(page_, i, metrics_) == CellKind::ROW
                     ? bar_of(own_names_[i], line.has_text ? line.text : Hue::BLUE)
                     : Bar{};
      double number = 0;
      if (bars_[i].on && !number_of(values[k] | "", number)) bars_[i] = Bar{};  // no number: a plain row
      if (!bars_[i].on) continue;
      const std::string name = name_for(names[k], own_names_[i], names_);
      if (!name.empty()) bar_name_w_ = std::max(bar_name_w_, spaced_width(small_caps(name, Font::BODY), Font::BODY));
      const ValueFont vf = row_font[row_of(page_, i)];
      bar_value_w_ = std::max(bar_value_w_, group_width(values[k] | "", vf));
    }
    for (int i = 0; i < shown; ++i) {
      const int k = order.from[i];
      paint_cell(i, names[k], values[k] | "", icons[k] | "", tones[k] | "", row_font[row_of(page_, i)]);
    }
    if (entities == 0) {
      // No entity yet: the sensor is new, or no entity carries the label. Say what to do, under the clock. (Every
      // tile hidden by its rule is not this: the place stays empty, without a word.)
      ui::set_text(message_, plugin_->text(data["wait"].isNull() ? "panel_empty" : "panel_waiting"));
    }

    if (!music_) paint_cover("");
    if (music_) {
      const bool spotify = std::strstr(player_, "spotify") != nullptr;
      ui::set_text(badge_icon_, ui::icon(spotify ? ICON_SPOTIFY : ICON_MUSIC));
      ui::set_tone(badge_icon_, spotify ? Tone::GOOD : Tone::NORMAL, theme::MUTED);
      const char *title = a["media_title"] | "", *artist = a["media_artist"] | "";
      // The badge: the source, the artist, "paused" when it is; the title under it on two lines (design/v6).
      std::string badge = spotify ? "Spotify" : plugin_->text("music");
      const auto add = [&badge](const std::string &part) {
        if (!part.empty()) badge += std::string(badge.empty() ? "" : " \xC2\xB7 ") + part;
      };
      if (title[0]) add(artist);
      if (!playing_) add(plugin_->text("paused"));
      ui::set_text(badge_, small_caps(badge, Font::BODY));
      ui::set_text(title_, title[0] ? title : artist);
      paint_cover(cover_address(a["cover_a"] | "", a["cover_b"] | "", track_mark(title, artist)));
      ui::set_text(lv_obj_get_child(keys_[PLAY_PAUSE], 0), ui::icon(playing_ ? ICON_PAUSE : ICON_PLAY));
      ui::set_text(lv_obj_get_child(keys_[VOL_DOWN], 0), ui::icon(muted_ ? ICON_MUTED : ICON_VOLUME_DOWN));
      ui::set_text(lv_obj_get_child(keys_[PREVIOUS], 0), ui::icon(ICON_PREVIOUS));
      ui::set_text(lv_obj_get_child(keys_[NEXT], 0), ui::icon(ICON_NEXT));
      ui::set_text(lv_obj_get_child(keys_[VOL_UP], 0), ui::icon(ICON_VOLUME_UP));
      paint_progress(epoch_);
    }
  }

  void on_tick(uint32_t epoch) override {
    epoch_ = epoch;
    if (!epoch) return;
    // The dot: lit in the even seconds. Only its own small box is drawn again; the cards only when the minute turns.
    const bool lit = page_.header && epoch % 2 == 0;
    if (lit != dot_lit_) {
      dot_lit_ = lit;
      shown(dot_, lit);
    }
    if (epoch / 60 != minute_) paint_clock(epoch);
    if (music_) paint_progress(epoch);
  }

  // The keys. Play and pause, and the mute, go through wish(): the player is not the step's entity, so the key shows
  // its other face when Home Assistant reports it, through the sensor, in on_state. The rest go as actions.
  void on_tap() override {
    if (!music_ || !player_[0]) return;
    const Key key = key_at(tessera::tap_point());
    switch (key) {
      case PLAY_PAUSE:
        tessera::wish(player_, tessera::Wish::PLAYING, playing_ ? "0" : "1");
        break;
      case PREVIOUS:
        tessera::action("media_player.media_previous_track", player_);
        break;
      case NEXT:
        tessera::action("media_player.media_next_track", player_);
        break;
      case VOL_DOWN:
      case VOL_UP:
        // A muted player: the first tap on a volume key takes the mute off and changes nothing else.
        if (muted_ && (features_ & VOLUME_MUTE)) tessera::wish(player_, tessera::Wish::MUTED, "0");
        else tessera::action(key == VOL_UP ? "media_player.volume_up" : "media_player.volume_down", player_);
        break;
      default:
        break;
    }
  }

  // Volume down held for a second and a half mutes the player, or takes the mute off.
  void on_hold() override {
    if (music_ && player_[0] && key_at(tessera::tap_point()) == VOL_DOWN && (features_ & VOLUME_MUTE))
      tessera::wish(player_, tessera::Wish::MUTED, muted_ ? "0" : "1");
  }

 private:
  struct Cell {
    lv_obj_t *box{}, *disc{}, *icon{}, *value{}, *unit{}, *name{};
    lv_obj_t *ends[2]{}, *zones[MAX_ZONES]{}, *knob{};  // the bar of a row (Glance Enriched)
  };

  // The board's sizes, through ui::mm() and its fonts (veille_logic.h, Metrics).
  static Metrics metrics_of(int width, int height) {
    Metrics m;
    m.width = width, m.height = height;
    m.margin = ui::mm(1), m.gap = ui::mm(3), m.small = ui::mm(2), m.one = ui::mm(1), m.key = ui::mm(10);
    m.bar = std::max(ui::px(4), ui::mm(1));
    m.wide_cell = ui::mm(24);
    m.digits = ui::line_height(Font::DIGITS), m.digits_large = ui::line_height(Font::DIGITS_LARGE);
    m.value = ui::line_height(Font::VALUE), m.headline = ui::line_height(Font::HEADLINE);
    m.title = ui::line_height(Font::TITLE), m.body_large = ui::line_height(Font::BODY_LARGE);
    m.body = ui::line_height(Font::BODY), m.icon = ui::line_height(Font::ICON);
    m.icon_small = ui::line_height(Font::ICON_SMALL);
    m.times = ui::text_width("00:00", Font::BODY);
    m.pair = ui::text_width("88", Font::DIGITS), m.pair_large = ui::text_width("88", Font::DIGITS_LARGE);
    m.min_cell = ui::mm(18);
    // Where the base line lies under the top of a line of each font, to set words of two sizes on one line.
    const auto ascent = [](Font f) {
      const lv_font_t *face = ui::font(f);
      return face ? face->line_height - face->base_line : ui::line_height(f) * 4 / 5;
    };
    m.base_value = ascent(Font::VALUE), m.base_headline = ascent(Font::HEADLINE), m.base_title = ascent(Font::TITLE);
    m.base_body_large = ascent(Font::BODY_LARGE), m.base_body = ascent(Font::BODY);
    return m;
  }

  static void put(lv_obj_t *obj, const Rect &r) {
    lv_obj_set_pos(obj, r.x, r.y);
    lv_obj_set_size(obj, std::max(1, r.w), std::max(1, r.h));
  }
  // The small capitals of design/v6: a letter spacing of one pixel of the reference look, the text in capitals when
  // the font holds them all (else as it is), and its width with the spacing.
  static int spacing() { return std::max(1, ui::px(1)); }
  static std::string small_caps(const std::string &text, Font font) {
    const std::string up = capitals(text.c_str());
    return ui::covers(up, font) ? up : text;
  }
  static int spaced_width(const std::string &text, Font font) {
    int glyphs = 0;
    for (unsigned char c : text) glyphs += (c & 0xC0) != 0x80;
    return ui::text_width(text, font) + spacing() * glyphs + 1;
  }
  // How wide a row's value stands: the number in its font, its unit small after it (design/v6).
  int group_width(const char *value, ValueFont vf) const {
    const Font font = vf == ValueFont::VALUE ? Font::VALUE : (vf == ValueFont::HEADLINE ? Font::HEADLINE : Font::TITLE);
    const ValueParts parts = split_value(value);
    const int unit = parts.unit.empty() ? 0 : metrics_.one / 2 + ui::text_width(parts.unit, Font::BODY) + 1;
    return ui::text_width(parts.number, font) + 1 + unit;
  }
  // A colour of the plugin (hue_of) as the bar draws it: whole, or toned down into the black glass for a zone the value
  // is not in. Mixed from roles of the theme, never a number.
  static lv_color_t bar_colour(Hue hue, bool whole) {
    const ClockColour c = role_of(hue);
    const lv_color_t full = ui::tone_color(c.tone, c.role);
    return whole ? full : lv_color_mix(full, ui::color(theme::CAMERA_PAGE), 96);
  }
  static void fill_of(lv_obj_t *part, lv_color_t colour) {
    if (!lv_color_eq(lv_obj_get_style_bg_color(part, LV_PART_MAIN), colour)) lv_obj_set_style_bg_color(part, colour, 0);
  }
  static void place_part(lv_obj_t *part, int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) {
      lv_obj_add_flag(part, LV_OBJ_FLAG_HIDDEN);
      return;
    }
    lv_obj_set_pos(part, x, y);
    lv_obj_set_size(part, w, h);
    lv_obj_remove_flag(part, LV_OBJ_FLAG_HIDDEN);
  }

  static int ascent_of(ValueFont f, const Metrics &m) {
    return f == ValueFont::VALUE ? m.base_value : (f == ValueFont::HEADLINE ? m.base_headline : m.base_title);
  }

  static void shown(lv_obj_t *obj, bool on) {
    if (on) lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
  }
  // A rectangle of the glass inside the band.
  Rect in_band(Rect r) const { return {r.x - page_.band.x, r.y - page_.band.y, r.w, r.h}; }

  // Where everything stands, with the music or without, for `n` entities: positions, sizes and fonts only.
  void place(bool music, int n) {
    music_ = music;
    count_ = n;
    page_ = layout(metrics_, n, music, keys_wanted_, weather_);
    const Metrics &m = metrics_;

    // The header: the cards, their digits' font and the hinge across the middle of the digits' line.
    const Font digits = page_.large ? Font::DIGITS_LARGE : Font::DIGITS;
    const int line = page_.large ? m.digits_large : m.digits;
    const int hinge = std::max(2, ui::px(2));
    for (int i = 0; i < 2; ++i) {
      put(cards_[i], page_.cards[i]);
      ui::set_font(digits_[i], digits);
      put(digits_[i], {0, page_.card_pad, page_.cards[i].w, line});
      put(hinges_[i], {0, page_.card_pad + (line - hinge) / 2, page_.cards[i].w, hinge});
      shown(cards_[i], page_.header);
    }
    put(dot_, page_.dot);
    dot_lit_ = false;
    shown(dot_, false);
    put(suffix_, page_.suffix);
    shown(suffix_, page_.header);
    lv_obj_set_style_text_align(date_, page_.date_align == Align::RIGHT    ? LV_TEXT_ALIGN_RIGHT
                                       : page_.date_align == Align::LEFT ? LV_TEXT_ALIGN_LEFT
                                                                         : LV_TEXT_ALIGN_CENTER, 0);
    put(date_, page_.date);
    shown(date_, page_.header);
    if (music) {
      // The weekday's small capitals stand on the base line of a BODY_LARGE line, over the date.
      const Rect &w = page_.weekday;
      put(weekday_, {w.x, w.y + m.base_body_large - m.base_body, w.w, m.body});
    }
    shown(weekday_, page_.header);
    for (lv_obj_t *part : {weather_icon_, weather_temp_, weather_unit_})
      shown(part, page_.header && page_.weather_shown);
    shown(weather_words_, false);  // until paint_weather knows its room

    // The cells.
    for (int i = 0; i < MAX_ITEMS; ++i) {
      Cell &cell = cells_[i];
      if (i >= page_.shown) {
        lv_obj_add_flag(cell.box, LV_OBJ_FLAG_HIDDEN);
        continue;
      }
      put(cell.box, cell_rect(page_, i));
      shown(cell.disc, kind_at(page_, i, m) == CellKind::WIDE);
      // A row of the list: square, a hairline (LINE) over it from the second on.
      lv_obj_set_style_radius(cell.box, page_.list ? 0 : m.small, 0);
      lv_obj_set_style_border_side(cell.box, LV_BORDER_SIDE_TOP, 0);
      lv_obj_set_style_border_color(cell.box, ui::color(theme::LINE), 0);
      lv_obj_set_style_border_width(cell.box, page_.list && i > 0 ? 1 : 0, 0);
      lv_obj_remove_flag(cell.box, LV_OBJ_FLAG_HIDDEN);
    }
    if (n == 0) {
      const Rect &g = page_.grid;
      lv_obj_set_size(message_, std::max(1, g.w), std::max(1, std::min(g.h, 3 * m.body_large)));
      lv_obj_set_pos(message_, g.x, g.y + std::max(0, (g.h - 3 * m.body_large) / 2));
    }
    shown(message_, n == 0 && entity_count_ == 0 && page_.grid.h > m.body_large);

    // The band.
    shown(band_, music);
    for (int i = 0; i < KEYS; ++i) {
      shown(keys_[i], music && page_.key_shown[i]);
      if (!music || !page_.key_shown[i]) continue;
      const Rect k = in_band(page_.keys[i]);
      put(keys_[i], k);
      lv_obj_t *icon = lv_obj_get_child(keys_[i], 0);
      lv_obj_set_width(icon, k.w);
      lv_obj_set_pos(icon, 0, (k.h - m.icon) / 2);
    }
    minute_ = UINT32_MAX;  // the cards and the date again, with their new places
    if (epoch_) paint_clock(epoch_);
    if (!music) return;
    put(band_, page_.band);
    put(cover_, in_band(page_.cover));
    if (cover_picture_) {
      put(cover_picture_, {0, 0, page_.cover.w, page_.cover.h});
      lv_obj_set_style_radius(cover_picture_, m.one * 3 / 2, 0);
    }
    lv_obj_set_width(cover_icon_, page_.cover.w);
    lv_obj_set_pos(cover_icon_, 0, (page_.cover.h - m.icon) / 2);
    put(badge_icon_, in_band(page_.badge_icon));
    put(badge_, in_band(page_.badge));
    {
      // The title on up to two lines, down to the bar at most.
      const Rect t = in_band(page_.title);
      put(title_, {t.x, t.y, t.w, std::max(1, std::min(2 * m.title, page_.bar.y - page_.title.y))});
    }
    put(artist_, in_band(page_.artist));
    put(elapsed_, in_band(page_.elapsed));
    put(total_, in_band(page_.total));
    put(bar_, in_band(page_.bar));
    lv_obj_set_style_radius(bar_, page_.bar.h / 2, 0);
    lv_obj_set_style_radius(fill_, page_.bar.h / 2, 0);
    lv_obj_set_size(fill_, 1, page_.bar.h);
    lv_obj_set_pos(fill_, 0, 0);
    fill_w_ = -1;
  }

  // The bar of a row (Glance Enriched, design/v8 "piste à zones"): between the column of the names (from `nx`) and the
  // column of the values, centred on `cy`, the height of the row's number. Each zone of the scale in its colour, toned
  // down but the one the value is in; a scale of one zone fills in its colour up to the cursor and is toned down after
  // it. The round ends are blocks under the first and the last zone; the cursor, white ringed with black, on top.
  void paint_bar(Cell &cell, const Bar &bar, double value, bool on, int nx, int row_w, int cy) {
    const Metrics &m = metrics_;
    const int thick = std::max(ui::px(6), m.one + 1), r = thick / 2;
    const int kd = 2 * thick + std::max(2, ui::px(4));  // the cursor's diameter
    const int x0 = nx + bar_name_w_ + m.gap, x1 = row_w - m.one - bar_value_w_ - m.gap;
    const int w = x1 - x0;
    if (!on || w < ui::mm(8)) {
      for (lv_obj_t *part : cell.ends) lv_obj_add_flag(part, LV_OBJ_FLAG_HIDDEN);
      for (lv_obj_t *part : cell.zones) lv_obj_add_flag(part, LV_OBJ_FLAG_HIDDEN);
      lv_obj_add_flag(cell.knob, LV_OBJ_FLAG_HIDDEN);
      return;
    }
    // The name stops before the bar.
    lv_obj_set_width(cell.name, std::max(1, x0 - m.small - nx));
    const int y = cy - thick / 2;
    // From a place on the scale to a pixel of the bar; the round ends take r at each side.
    auto at = [&](double v) { return x0 + r + static_cast<int>(bar_fraction(bar, v) * (w - 2 * r) + 0.5); };
    const int kx = at(value);
    const int active = zone_at(bar, value);
    lv_color_t first, last;
    for (int z = 0; z < MAX_ZONES; ++z) {
      if (bar.zones == 1 && z < 2) {
        // One zone: whole up to the cursor, toned down after it.
        const lv_color_t c = bar_colour(bar.hue[0], z == 0);
        fill_of(cell.zones[z], c);
        if (z == 0) place_part(cell.zones[z], x0 + r, y, kx - x0 - r, thick);
        else place_part(cell.zones[z], kx, y, x1 - r - kx, thick);
        continue;
      }
      if (z >= bar.zones) {
        lv_obj_add_flag(cell.zones[z], LV_OBJ_FLAG_HIDDEN);
        continue;
      }
      const lv_color_t c = bar_colour(bar.hue[z], z == active);
      fill_of(cell.zones[z], c);
      const int a = z == 0 ? x0 + r : at(bar.edge[z]), b = z == bar.zones - 1 ? x1 - r : at(bar.edge[z + 1]);
      place_part(cell.zones[z], a, y, b - a, thick);
    }
    if (bar.zones == 1) {
      first = bar_colour(bar.hue[0], true);
      last = bar_colour(bar.hue[0], kx >= x1 - r);
    } else {
      first = bar_colour(bar.hue[0], active == 0);
      last = bar_colour(bar.hue[bar.zones - 1], active == bar.zones - 1);
    }
    fill_of(cell.ends[0], first);
    fill_of(cell.ends[1], last);
    place_part(cell.ends[0], x0, y, thick, thick);
    place_part(cell.ends[1], x1 - thick, y, thick, thick);
    place_part(cell.knob, kx - kd / 2, cy - kd / 2, kd, kd);
  }

  // One entity in its cell: the icon in its tone, the value in the font of its row (`vf`), the name.
  void paint_cell(int i, const char *label, const char *value, const char *icon, const char *tone, ValueFont vf) {
    Cell &cell = cells_[i];
    const Metrics &m = metrics_;
    const Rect r = cell_rect(page_, i);
    const CellKind kind = kind_at(page_, i, m);  // a row of the list (veille v3)
    // The tile's own colours, written in its line ("Salon = mdi:sofa Salon #ambre/bleu ; >25 #rouge", veille_logic.h,
    // colours_for: the rules by the entity's value and tone), else the options of the group Colours.
    const CellColours own = colours_for(own_names_[i], value, tone);  // its rules by state included
    const Mood mood = colours_ ? mood_of(tone) : Mood::NORMAL;
    // A row with a bar (Glance Enriched): the colours written in its line are the bar's, its words stay white.
    const Bar &bar = bars_[i];
    double number = 0;
    const bool with_bar = bar.on && number_of(value, number);
    const Hue text_hue = with_bar ? Hue::WHITE : (own.has_text ? own.text : text_hue_);
    const Ground ground = own.has_ground ? own.ground : ground_;
    ui::set_fill(cell.box, Tone::NORMAL, ground_role(ground));
    lv_obj_set_style_bg_opa(cell.box, ground_opa(ground), 0);
    // The icon: the person's own ("mdi:sofa" in the option of its place) when Tessera's set holds it, else Home
    // Assistant's (icon_for).
    ui::set_text(cell.icon, ui::icon(icon_for(icon, own_names_[i])));
    if (!with_bar || mood == Mood::ALERT)  // with a bar, the icon takes its zone's colour (below)
      ui::set_tone(cell.icon, mood == Mood::ON ? Tone::ACCENT : (mood == Mood::ALERT ? Tone::ALERT : Tone::NORMAL),
                   kind == CellKind::WIDE ? theme::INK : theme::MUTED);
    // The words: white by default (the value in INK, the name in MUTED), else both in the person's colour; an alert
    // keeps its red value.
    if (with_bar && mood != Mood::ALERT) {
      const ClockColour z = role_of(bar.hue[zone_at(bar, number)]);
      ui::set_tone(cell.icon, z.tone, z.role);
    }
    const ClockColour words = role_of(text_hue);
    const bool own_colour = text_hue != Hue::WHITE;
    ui::set_tone(cell.value, mood == Mood::ALERT ? Tone::ALERT : words.tone, words.role);
    ui::set_tone(cell.name, own_colour ? words.tone : Tone::NORMAL, own_colour ? words.role : theme::MUTED);
    ui::set_tone(cell.unit, own_colour ? words.tone : Tone::NORMAL, own_colour ? words.role : theme::MUTED);
    // In a row of the list the number and its unit apart ("20,5" and "°C", design/v6), elsewhere the value whole.
    const ValueParts parts = kind == CellKind::ROW ? split_value(value) : ValueParts{value, ""};
    const bool split = !parts.unit.empty();
    ui::set_text(cell.value, parts.number);
    ui::set_text(cell.unit, parts.unit);
    shown(cell.unit, split);
    // The name: Home Assistant's, the person's own or none (name_for); without one the value stands in the middle. In a
    // row of the list in small capitals, spaced.
    const std::string name = name_for(label, own_names_[i], names_);
    const bool named = !name.empty();
    const int nh = named ? m.body : 0;
    ui::set_text(cell.name, kind == CellKind::ROW ? small_caps(name, Font::BODY) : name);
    lv_obj_set_style_text_letter_space(cell.name, kind == CellKind::ROW ? spacing() : 0, 0);
    shown(cell.name, named);

    const Font font = vf == ValueFont::VALUE ? Font::VALUE : (vf == ValueFont::HEADLINE ? Font::HEADLINE : Font::TITLE);
    const int vh = value_height(vf, m);
    if (kind != CellKind::WIDE && lv_obj_get_parent(cell.icon) != cell.box) lv_obj_set_parent(cell.icon, cell.box);
    if (kind != CellKind::ROW) paint_bar(cell, bar, 0, false, 0, 0, 0);  // a bar only in a row of the list
    if (kind == CellKind::ROW) {
      // A row of the list (design/v5 track D): the icon at the left, the name beside it, the value at the right; the
      // number, its unit and the name on one base line (design/v6).
      const int s = m.icon_small, x0 = m.one, nx = x0 + s + m.small;
      const int uw = split ? ui::text_width(parts.unit, Font::BODY) + 1 : 0, ug = split ? m.one / 2 : 0;
      const int group = std::min(ui::text_width(parts.number, font) + 1 + ug + uw, r.w / 2);
      const int vw = std::max(1, group - ug - uw);
      const int top = (r.h - vh) / 2, base = top + ascent_of(vf, m);
      ui::set_font(cell.value, font);
      ui::set_font(cell.name, Font::BODY);
      lv_obj_set_style_text_align(cell.value, LV_TEXT_ALIGN_RIGHT, 0);
      lv_obj_set_style_text_align(cell.name, LV_TEXT_ALIGN_LEFT, 0);
      lv_obj_set_width(cell.icon, s);
      lv_obj_set_pos(cell.icon, x0, (r.h - s) / 2);
      lv_obj_set_width(cell.value, vw);
      lv_obj_set_pos(cell.value, r.w - m.one - group, top);
      lv_obj_set_width(cell.unit, std::max(1, uw));
      lv_obj_set_pos(cell.unit, r.w - m.one - uw, base - m.base_body);
      lv_obj_set_width(cell.name, std::max(1, r.w - m.one - group - m.small - nx));
      lv_obj_set_pos(cell.name, nx, base - m.base_body);
      paint_bar(cell, bar, with_bar ? number : 0, with_bar, nx, r.w, base - ascent_of(vf, m) * 38 / 100);
    } else if (kind == CellKind::COMPACT) {
      // The icon at the left, the value over the name at its right.
      const int p = m.one * 6 / 5, s = m.icon_small, tx = p + s + m.one, tw = std::max(1, r.w - p - tx);
      const int top = (r.h - vh - nh) / 2;
      ui::set_font(cell.value, font);
      lv_obj_set_style_text_align(cell.value, LV_TEXT_ALIGN_LEFT, 0);
      lv_obj_set_style_text_align(cell.name, LV_TEXT_ALIGN_LEFT, 0);
      lv_obj_set_width(cell.icon, s);
      lv_obj_set_pos(cell.icon, p, (r.h - s) / 2);
      lv_obj_set_width(cell.value, tw);
      lv_obj_set_pos(cell.value, tx, top);
      lv_obj_set_width(cell.name, tw);
      lv_obj_set_pos(cell.name, tx, top + vh);
    } else if (kind == CellKind::STACKED) {
      // Icon, value and name stacked, in the middle of the cell.
      const int w = std::max(1, r.w - 2 * m.one);
      const int top = (r.h - (m.icon_small + vh + nh)) / 2;
      ui::set_font(cell.value, font);
      lv_obj_set_style_text_align(cell.value, LV_TEXT_ALIGN_CENTER, 0);
      lv_obj_set_style_text_align(cell.name, LV_TEXT_ALIGN_CENTER, 0);
      lv_obj_set_width(cell.icon, r.w);
      lv_obj_set_pos(cell.icon, 0, top);
      lv_obj_set_width(cell.value, w);
      lv_obj_set_pos(cell.value, m.one, top + m.icon_small);
      lv_obj_set_width(cell.name, w);
      lv_obj_set_pos(cell.name, m.one, top + m.icon_small + vh);
    } else {
      // A wide cell: the icon on a disc at the left, the value over the name.
      const int pad = m.small, disc = std::min(r.h - 2 * pad, m.one * 13 / 2);
      const int tx = pad + disc + m.small, tw = std::max(1, r.w - pad - tx);
      const int top = (r.h - vh - nh) / 2;
      put(cell.disc, {pad, (r.h - disc) / 2, disc, disc});
      ui::set_fill(cell.disc, mood == Mood::ON ? Tone::ACCENT : Tone::NORMAL, theme::TRACK);
      lv_obj_set_style_bg_opa(cell.disc, mood == Mood::ON ? LV_OPA_30 : LV_OPA_COVER, 0);
      ui::set_font(cell.value, font);
      lv_obj_set_style_text_align(cell.value, LV_TEXT_ALIGN_LEFT, 0);
      lv_obj_set_style_text_align(cell.name, LV_TEXT_ALIGN_LEFT, 0);
      lv_obj_set_parent(cell.icon, cell.disc);
      lv_obj_set_width(cell.icon, disc);
      lv_obj_set_pos(cell.icon, 0, (disc - m.icon_small) / 2);
      lv_obj_set_width(cell.value, tw);
      lv_obj_set_pos(cell.value, tx, top);
      lv_obj_set_width(cell.name, tw);
      lv_obj_set_pos(cell.name, tx, top + vh);
    }
  }

  // The time on the cards, the weekday and the date, in the screen's words and language: once a minute.
  void paint_clock(uint32_t epoch) {
    minute_ = epoch / 60;
    // "21:47", or "9:47 PM" on 12 hours: the hours and the minutes on the cards (digits only, which both fonts of the
    // cards hold), what follows them at the foot of the minutes' card.
    const ClockParts parts = clock_parts(tessera::clock_text(epoch));
    ui::set_text(digits_[0], parts.hours);
    ui::set_text(digits_[1], parts.minutes);
    ui::set_text(suffix_, parts.suffix);
    const tessera::LocalTime t = tessera::local_time(epoch);
    char key[12];
    std::snprintf(key, sizeof(key), "day_%d", t.weekday);
    const std::string weekday = plugin_->text(key);
    std::snprintf(key, sizeof(key), "month_%d", t.month);
    std::string date = tessera::fill(plugin_->text("date"), "month", plugin_->text(key));
    date = tessera::fill(date.c_str(), "day", std::to_string(t.day));
    // The weekday in small capitals; with the music over the date, at the right of the cards; without, both on one
    // line under them, at the right ("SUNDAY  December 6"), on the base line of the temperature (design/v6).
    const std::string day = small_caps(weekday, Font::BODY);
    ui::set_text(weekday_, day);
    ui::set_text(date_, date);
    if (!music_) {
      const Metrics &m = metrics_;
      const Rect &d = page_.date;
      const int base = weather_base();
      const int dw = std::min(d.w, ui::text_width(date, Font::BODY_LARGE) + 1);
      const int ww = spaced_width(day, Font::BODY);
      const bool with_day = dw + m.small + ww <= d.w;
      put(date_, {d.x + d.w - dw, base - m.base_body_large, dw, m.body_large});
      put(weekday_, {d.x + d.w - dw - m.small - ww, base - m.base_body, ww, m.body});
      shown(weekday_, page_.header && with_day);
      // Beside the weather, the room the two take at the right, so the weather's words never lie over them.
      date_w_ = dw + (with_day ? m.small + ww : 0);
    }
    paint_weather();
  }

  // The weather, from the left of its place: the icon in the colour of the state (a role of the theme, red the alert's
  // tone) over the temperature with the music; without, the icon, the temperature and the short words of the state
  // on one line, the words in the room the date leaves, cut with dots or left out when it is short.
  void paint_weather() {
    if (!page_.header || !page_.weather_shown) return;
    const Metrics &m = metrics_;
    const WeatherLook look = weather_look(weather_state_);
    if (!look.icon) return;
    theme::Role role = theme::INK;
    Tone tone = Tone::NORMAL;
    switch (look.tint) {
      case Tint::AMBER: role = theme::MARK_AMBER; break;
      case Tint::PURPLE: role = theme::MARK_PURPLE; break;
      case Tint::BLUE: role = theme::ACCENT; break;
      case Tint::GREY: role = theme::MUTED; break;
      case Tint::RED: tone = Tone::ALERT; break;
      case Tint::WHITE: break;
    }
    ui::set_text(weather_icon_, ui::icon(look.icon));
    ui::set_tone(weather_icon_, tone, role);
    // The temperature as its number, large, and its unit, small, on one base line (design/v6).
    const ValueParts parts = split_value(weather_temperature_);
    const bool split = !parts.unit.empty();
    ui::set_text(weather_temp_, parts.number);
    ui::set_text(weather_unit_, parts.unit);
    const Rect &z = page_.weather;
    const int uw = split ? ui::text_width(parts.unit, Font::BODY) + 1 : 0, ug = split ? m.one / 2 : 0;
    const int temp_w = std::max(1, std::min(z.w - ug - uw, ui::text_width(parts.number, Font::HEADLINE) + 1));
    if (page_.weather_stacked) {
      const int top = z.y + (z.h - m.icon - m.headline) / 2, base = top + m.icon + m.base_headline;
      put(weather_icon_, {z.x, top, m.icon, m.icon});
      put(weather_temp_, {z.x, top + m.icon, temp_w, m.headline});
      put(weather_unit_, {z.x + temp_w + ug, base - m.base_body, std::max(1, uw), m.body});
      shown(weather_unit_, page_.header && split);
      shown(weather_words_, false);
      return;
    }
    const std::string words = small_caps(plugin_->text(look.key), Font::BODY);
    ui::set_text(weather_words_, words);
    const int tx = z.x + m.icon + m.one, head = m.icon + m.one + temp_w + ug + uw;
    const int room = z.w - date_w_ - m.gap - head - m.small;
    const int full = spaced_width(words, Font::BODY);
    const int words_w = std::min(full, room);
    // Whole, or cut with dots while at least a few letters stay.
    const bool with_words = !words.empty() && (words_w >= full || words_w >= spaced_width("ABC\xE2\x80\xA6", Font::BODY));
    const int base = weather_base();
    put(weather_icon_, {z.x, z.y + (z.h - m.icon) / 2, m.icon, m.icon});
    put(weather_temp_, {tx, base - m.base_headline, temp_w, m.headline});
    put(weather_unit_, {tx + temp_w + ug, base - m.base_body, std::max(1, uw), m.body});
    shown(weather_unit_, page_.header && split);
    put(weather_words_, {z.x + head + m.small, base - m.base_body, std::max(1, words_w), m.body});
    shown(weather_words_, with_words);
  }

  // The base line of the line under the large time: the temperature's when the weather is there, else the date's.
  int weather_base() const {
    const Metrics &m = metrics_;
    if (page_.weather_shown) return page_.weather.y + (page_.weather.h - m.headline) / 2 + m.base_headline;
    return page_.date.y + m.base_body_large;
  }

  // The cover's place asks for its picture only when the address changed (a new track, a new token).
  void paint_cover(const std::string &address) {
    // A mark of the address is kept, not the address: nothing of the saver's own in the chip's memory but numbers.
    const uint32_t mark = address.empty() ? 0 : track_mark(address.c_str(), "") | 1u;
    if (!cover_picture_ || mark == cover_mark_) return;
    cover_mark_ = mark;
    ui::set_picture(cover_picture_, address, tessera::Fit::COVER);
  }

  // The bar and the two times: hidden for a stream without a length (a radio), painted only where they changed.
  void paint_progress(uint32_t epoch) {
    const bool known = duration_ > 0;
    shown(bar_, known);
    shown(elapsed_, false);  // the compact band writes both times in `total_`
    shown(total_, known);
    if (!known) return;
    const uint32_t pos = position_now(position_, position_at_, epoch, playing_, duration_);
    const int w = progress_width(pos, duration_, page_.bar.w);
    if (w != fill_w_) {
      fill_w_ = w;
      lv_obj_set_width(fill_, std::max(w, 1));
      shown(fill_, w > 0);
    }
    ui::set_text(total_, duration_text(pos) + " / " + duration_text(static_cast<uint32_t>(duration_)));
  }

  // The key under the finger (tap_point() is in the glass's pixels), with the bit of room around it a key takes.
  Key key_at(tessera::Point p) const {
    const int slack = ui::px(6);
    for (int i = 0; i < KEYS; ++i) {
      if (lv_obj_has_flag(keys_[i], LV_OBJ_FLAG_HIDDEN)) continue;
      lv_area_t a;
      lv_obj_get_coords(keys_[i], &a);
      if (p.x >= a.x1 - slack && p.x <= a.x2 + slack && p.y >= a.y1 - slack && p.y <= a.y2 + slack)
        return static_cast<Key>(i);
    }
    return NONE;
  }

  tessera::Plugin *plugin_;
  Metrics metrics_;
  Page page_;
  bool names_ = true;
  char lines_[MAX_ITEMS][65] = {};      // the lines of the option `tiles`: a text of at most 64 characters each
  int line_count_ = 0;
  char own_names_[MAX_ITEMS][65] = {};  // each tile's own icon, name and colours, by its place on the glass
  Bar bars_[MAX_ITEMS] = {};               // each row's bar (bar_of), by its place on the glass
  int bar_name_w_ = 0, bar_value_w_ = 0;  // the columns of the names and the values of the rows with a bar
  bool colours_ = true, music_ = false, playing_ = false, muted_ = false;
  Ground ground_ = Ground::CARD;
  Hue text_hue_ = Hue::WHITE;
  bool keys_wanted_[KEYS] = {};
  int count_ = -1, fill_w_ = -1, entity_count_ = 0;  // count_: the tiles laid out; entity_count_: the sensor's entities
  bool dot_lit_ = false;
  uint32_t features_ = 0, position_at_ = 0, epoch_ = 0, minute_ = UINT32_MAX;
  float duration_ = 0, position_ = 0;
  char player_[128] = "";
  lv_obj_t *cards_[2]{}, *digits_[2]{}, *hinges_[2]{}, *dot_{}, *suffix_{}, *weekday_{}, *date_{}, *message_{};
  lv_obj_t *weather_icon_{}, *weather_temp_{}, *weather_unit_{}, *weather_words_{};
  bool weather_ = false;
  int date_w_ = 0;  // the width of the date's line without the music, for the weather's words beside it
  char weather_state_[24] = "", weather_temperature_[24] = "";
  Cell cells_[MAX_ITEMS];
  uint32_t cover_mark_ = UINT32_MAX;  // never a mark: the first address always goes
  lv_obj_t *cover_picture_{};
  lv_obj_t *band_{}, *cover_{}, *cover_icon_{}, *badge_icon_{}, *badge_{}, *title_{}, *artist_{}, *elapsed_{}, *total_{};
  lv_obj_t *bar_{}, *fill_{}, *keys_[KEYS]{};
};

void Veille::setup() {
  // The id is the saver's id in the manifest, and its step must be the manifest's.
  add_saver("page", tessera::SaverStep::OWN, [this]() { return new PageSaver(this); });
}

}  // namespace esphome::glance_enriched
