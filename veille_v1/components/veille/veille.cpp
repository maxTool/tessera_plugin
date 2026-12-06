#include "veille.h"
#include "icons.h"
#include "veille_logic.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace esphome::veille {

using tessera::Font;
using tessera::Tone;
namespace ui = tessera::ui;

// =====================================================================================================================
// The panel: a step of its own (plugin API 0.14). Its entity is the sensor that homeassistant/packages/
// tessera_veille.yaml makes; its attributes carry the entities the person picked in Home Assistant (by the label
// "Tessera veille", or a list), as four lists of the same length: `labels` (their names), `values` (their state in
// Home Assistant's words, with the unit), `icons` (a Material Design Icons name) and `tones` ("on", "alert" or "").
// It draws the time and the date at the top, then up to eight cells in a grid that fits the glass.
// =====================================================================================================================
class PanelSaver : public tessera::Saver {
 public:
  explicit PanelSaver(tessera::Plugin *plugin) : plugin_(plugin) {}

  void show(const tessera::SaverContext &c) override {
    clock_on_ = c.options["clock"] | true;
    date_on_ = c.options["date"] | true;
    colours_ = c.options["colours"] | true;
    cards_ = std::strcmp(c.options["style"] | "cards", "plain") != 0;
    const char *columns = c.options["columns"] | "auto";
    columns_ = std::strcmp(columns, "auto") == 0 ? 0 : std::atoi(columns);

    const int m = ui::mm(5);
    gap_ = ui::mm(3);
    int y = m;
    if (clock_on_) {
      time_ = ui::label(c.parent, Font::DIGITS, theme::INK);
      lv_obj_set_pos(time_, m, y);
      y += ui::line_height(Font::DIGITS);
    }
    if (date_on_) {
      date_ = ui::label(c.parent, Font::BODY_LARGE, theme::MUTED);
      lv_obj_set_pos(date_, m, y);
      y += ui::line_height(Font::BODY_LARGE);
    }
    if (clock_on_ || date_on_) y += gap_;
    area_x_ = m;
    area_y_ = y;
    area_w_ = c.width - 2 * m;
    area_h_ = std::max(ui::mm(10), c.height - y - m);

    for (auto &cell : cells_) {
      cell.box = ui::block(c.parent, theme::CARD);
      lv_obj_set_style_radius(cell.box, ui::mm(3), 0);
      if (!cards_) lv_obj_set_style_bg_opa(cell.box, LV_OPA_TRANSP, 0);
      cell.icon = ui::label(cell.box, Font::ICON, theme::MUTED);
      cell.value = ui::label(cell.box, Font::VALUE, theme::INK);
      lv_label_set_long_mode(cell.value, LV_LABEL_LONG_CLIP);
      cell.name = ui::label(cell.box, Font::BODY, theme::MUTED);
      lv_label_set_long_mode(cell.name, LV_LABEL_LONG_CLIP);
      lv_obj_add_flag(cell.box, LV_OBJ_FLAG_HIDDEN);
    }
    // What the panel says while it has no entity to show.
    message_ = ui::text(c.parent, Font::BODY_LARGE, theme::MUTED);
    lv_obj_set_width(message_, area_w_);
    lv_obj_set_style_text_align(message_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(message_, area_x_, area_y_ + area_h_ / 3);
    lv_obj_add_flag(message_, LV_OBJ_FLAG_HIDDEN);
  }

  void on_state(JsonObjectConst data) override {
    JsonObjectConst a = data["attributes"];
    JsonArrayConst labels = a["labels"], values = a["values"], icons = a["icons"], tones = a["tones"];
    const int n = labels.isNull() ? 0 : std::min<int>(labels.size(), MAX_ITEMS);
    if (n == 0) {
      // No entity yet: the sensor is new, or no entity carries the label. Say what to do.
      ui::set_text(message_, plugin_->text(data["wait"].isNull() ? "panel_empty" : "panel_waiting"));
      lv_obj_remove_flag(message_, LV_OBJ_FLAG_HIDDEN);
      for (auto &cell : cells_) lv_obj_add_flag(cell.box, LV_OBJ_FLAG_HIDDEN);
      count_ = 0;
      return;
    }
    lv_obj_add_flag(message_, LV_OBJ_FLAG_HIDDEN);
    if (n != count_) layout(n);
    for (int i = 0; i < n; ++i) {
      Cell &cell = cells_[i];
      ui::set_text(cell.name, labels[i] | "");
      ui::set_text(cell.value, values[i] | "");
      ui::set_text(cell.icon, ui::icon(icon_by_name(icons[i] | "")));
      const Mood mood = colours_ ? mood_of(tones[i] | "") : Mood::NORMAL;
      ui::set_tone(cell.icon, mood == Mood::ON ? Tone::ACCENT : (mood == Mood::ALERT ? Tone::ALERT : Tone::NORMAL),
                   theme::MUTED);
      ui::set_tone(cell.value, mood == Mood::ALERT ? Tone::ALERT : Tone::NORMAL, theme::INK);
    }
  }

  void on_tick(uint32_t epoch) override {
    if (!epoch) return;
    if (time_) ui::set_text(time_, tessera::clock_text(epoch));
    if (date_) ui::set_text(date_, tessera::date_text(epoch));
  }

 private:
  struct Cell {
    lv_obj_t *box{}, *icon{}, *value{}, *name{};
  };

  // Where the cells stand for `n` entities, and the size of their words: only when the number of entities changes.
  void layout(int n) {
    count_ = n;
    const Grid g = grid_for(n, area_w_, area_h_, gap_, columns_);
    const int pad = std::max(ui::mm(2), std::min(g.cell_w, g.cell_h) / 12);
    const int icon_h = ui::line_height(Font::ICON), name_h = ui::line_height(Font::BODY);
    const int inner = g.cell_h - 2 * pad;
    // The icon above the value when the cell is high enough, else beside it at the right.
    Font value_font = Font::VALUE;
    bool stacked = inner >= icon_h + ui::line_height(Font::VALUE) + name_h;
    if (!stacked) {
      value_font = inner >= ui::line_height(Font::VALUE) + name_h ? Font::VALUE : Font::HEADLINE;
      if (inner < ui::line_height(value_font) + name_h) value_font = Font::TITLE;
    }
    const int value_h = ui::line_height(value_font);
    for (int i = 0; i < MAX_ITEMS; ++i) {
      Cell &cell = cells_[i];
      if (i >= n) {
        lv_obj_add_flag(cell.box, LV_OBJ_FLAG_HIDDEN);
        continue;
      }
      const int col = i % g.cols, row = i / g.cols;
      // A last row that is not full stands in the middle.
      const int in_row = row == g.rows - 1 ? n - row * g.cols : g.cols;
      const int offset = (g.cols - in_row) * (g.cell_w + gap_) / 2;
      lv_obj_set_size(cell.box, g.cell_w, g.cell_h);
      lv_obj_set_pos(cell.box, area_x_ + offset + col * (g.cell_w + gap_), area_y_ + row * (g.cell_h + gap_));
      ui::set_font(cell.value, value_font);
      if (stacked) {
        lv_obj_set_pos(cell.icon, pad, pad);
        const int name_y = g.cell_h - pad - name_h;
        lv_obj_set_width(cell.name, g.cell_w - 2 * pad);
        lv_obj_set_pos(cell.name, pad, name_y);
        lv_obj_set_width(cell.value, g.cell_w - 2 * pad);
        lv_obj_set_pos(cell.value, pad, name_y - value_h);
      } else {
        const int text_w = std::max(1, g.cell_w - 3 * pad - icon_h);
        const int top = (g.cell_h - value_h - name_h) / 2;
        lv_obj_set_pos(cell.icon, g.cell_w - pad - icon_h, (g.cell_h - icon_h) / 2);
        lv_obj_set_width(cell.value, text_w);
        lv_obj_set_pos(cell.value, pad, top);
        lv_obj_set_width(cell.name, text_w);
        lv_obj_set_pos(cell.name, pad, top + value_h);
      }
      lv_obj_remove_flag(cell.box, LV_OBJ_FLAG_HIDDEN);
    }
  }

  tessera::Plugin *plugin_;
  bool clock_on_ = true, date_on_ = true, colours_ = true, cards_ = true;
  int columns_ = 0, count_ = -1, gap_ = 0;
  int area_x_ = 0, area_y_ = 0, area_w_ = 0, area_h_ = 0;
  lv_obj_t *time_{}, *date_{}, *message_{};
  Cell cells_[MAX_ITEMS];
};

// =====================================================================================================================
// The music face (plugin API 0.14): the cover of what plays, the title, the artist and the album, where the track
// stands, and five keys that work without waking the screen: volume down, previous, play and pause, next, volume up.
// Made for Spotify (its mark in Spotify's green when the player is Spotify's), it draws any player the music step
// shows. The cover is the step's own picture ("step:"). Play and pause, and the mute, go through tessera::wish(): the
// key shows its other face at once and Home Assistant squares it. Previous, next and the volume go as actions.
// =====================================================================================================================

// Home Assistant's MediaPlayerEntityFeature: the bits of the music step's `features` that decide the keys.
constexpr uint32_t PAUSE = 1, VOLUME_SET = 4, VOLUME_MUTE = 8, PREVIOUS_TRACK = 16, NEXT_TRACK = 32,
                   VOLUME_STEP = 1024, PLAY = 16384;
// Icons of Tessera's set.
constexpr uint32_t ICON_PLAY = 0xF040A, ICON_PAUSE = 0xF03E4, ICON_NEXT = 0xF04AD, ICON_PREVIOUS = 0xF04AE,
                   ICON_VOLUME_UP = 0xF075D, ICON_VOLUME_DOWN = 0xF075E, ICON_MUTED = 0xF0581, ICON_SPOTIFY = 0xF04C7,
                   ICON_MUSIC = 0xF075A;
// The keys, left to right.
enum Key : uint8_t { VOL_DOWN, PREVIOUS, PLAY_PAUSE, NEXT, VOL_UP, KEYS, NONE = KEYS };

class SpotifySaver : public tessera::Saver {
 public:
  void show(const tessera::SaverContext &c) override {
    keys_on_ = c.options["keys"] | true;
    volume_on_ = c.options["volume"] | true;
    progress_on_ = c.options["progress"] | true;
    album_on_ = c.options["album"] | true;
    clock_on_ = c.options["clock"] | true;

    const int m = ui::mm(5), gap = ui::mm(3);
    const bool wide = c.width * 10 >= c.height * 13;
    const int badge_h = ui::line_height(Font::BODY_LARGE), title_h = ui::line_height(Font::HEADLINE),
              artist_h = ui::line_height(Font::BODY_LARGE), album_h = album_on_ ? ui::line_height(Font::BODY) : 0,
              bar_h = std::max(ui::px(4), ui::mm(1)), times_h = ui::line_height(Font::BODY);
    const int progress_h = progress_on_ ? bar_h + ui::mm(1) + times_h + gap : 0;

    // The column of words and keys, and the size of the keys that fit in it.
    int side, cover_x, cover_y, col_x, col_w, col_y, title_lines;
    if (wide) {
      side = std::min(c.height - 2 * m, c.width * 45 / 100);
      cover_x = m;
      cover_y = (c.height - side) / 2;
      col_x = cover_x + side + ui::mm(5);
      col_w = c.width - col_x - m;
      title_lines = 2;
    } else {
      col_x = m;
      col_w = c.width - 2 * m;
      title_lines = 1;
      side = cover_x = cover_y = 0;  // below, once the column's height is known
    }
    fit_keys(col_w, gap);
    const int keys_h = keys_on_ ? key_ : 0;
    const int block = badge_h + gap / 2 + title_lines * title_h + artist_h + album_h + gap + progress_h + keys_h;
    if (wide) {
      col_y = std::max(m, cover_y + (side - block) / 2);
    } else {
      col_y = c.height - m - block;
      side = std::max(0, std::min(col_y - gap - m, col_w));
      cover_x = (c.width - side) / 2;
      cover_y = m + std::max(0, (col_y - gap - m - side) / 2);
    }

    // The cover. A board without pictures never shows the music step.
    if (ui::pictures() && side > 0) {
      cover_ = ui::picture(c.parent);
      lv_obj_set_size(cover_, side, side);
      lv_obj_set_pos(cover_, cover_x, cover_y);
      lv_obj_set_style_radius(cover_, ui::mm(2), 0);
    }

    const lv_text_align_t align = wide ? LV_TEXT_ALIGN_LEFT : LV_TEXT_ALIGN_CENTER;
    int y = col_y;
    // The badge: Spotify's mark (or a note) and the player's name; the time at the right of the same line.
    const int icon_w = ui::line_height(Font::ICON_SMALL);
    badge_icon_ = ui::label(c.parent, Font::ICON_SMALL, theme::MUTED);
    badge_ = ui::label(c.parent, Font::BODY_LARGE, theme::MUTED);
    lv_label_set_long_mode(badge_, LV_LABEL_LONG_CLIP);
    const int clock_w = clock_on_ ? col_w / 3 : 0;
    lv_obj_set_pos(badge_icon_, col_x, y + (badge_h - icon_w) / 2);
    lv_obj_set_width(badge_, std::max(1, col_w - icon_w - ui::mm(2) - clock_w));
    lv_obj_set_pos(badge_, col_x + icon_w + ui::mm(2), y);
    if (clock_on_) {
      clock_ = ui::label(c.parent, Font::BODY_LARGE, theme::MUTED);
      lv_obj_set_width(clock_, clock_w);
      lv_obj_set_style_text_align(clock_, LV_TEXT_ALIGN_RIGHT, 0);
      lv_obj_set_pos(clock_, col_x + col_w - clock_w, y);
    }
    y += badge_h + gap / 2;

    title_ = ui::text(c.parent, Font::HEADLINE, theme::INK);
    lv_obj_set_size(title_, col_w, title_lines * title_h);
    lv_obj_set_pos(title_, col_x, y);
    lv_obj_set_style_text_align(title_, align, 0);
    y += title_lines * title_h;
    artist_ = ui::label(c.parent, Font::BODY_LARGE, theme::MUTED);
    lv_label_set_long_mode(artist_, LV_LABEL_LONG_CLIP);
    lv_obj_set_width(artist_, col_w);
    lv_obj_set_pos(artist_, col_x, y);
    lv_obj_set_style_text_align(artist_, align, 0);
    y += artist_h;
    if (album_on_) {
      album_ = ui::label(c.parent, Font::BODY, theme::SUBTLE);
      lv_label_set_long_mode(album_, LV_LABEL_LONG_CLIP);
      lv_obj_set_width(album_, col_w);
      lv_obj_set_pos(album_, col_x, y);
      lv_obj_set_style_text_align(album_, align, 0);
      y += album_h;
    }
    y += gap;

    // Where the track stands: a bar and the two times under it.
    if (progress_on_) {
      bar_w_ = col_w;
      bar_ = ui::block(c.parent, theme::TRACK);
      lv_obj_set_style_radius(bar_, bar_h / 2, 0);
      lv_obj_set_size(bar_, bar_w_, bar_h);
      lv_obj_set_pos(bar_, col_x, y);
      fill_ = ui::block(bar_, theme::ACCENT);
      lv_obj_set_style_radius(fill_, bar_h / 2, 0);
      lv_obj_set_size(fill_, 0, bar_h);
      lv_obj_set_pos(fill_, 0, 0);
      lv_obj_add_flag(fill_, LV_OBJ_FLAG_HIDDEN);
      elapsed_ = ui::label(c.parent, Font::BODY, theme::MUTED);
      lv_obj_set_pos(elapsed_, col_x, y + bar_h + ui::mm(1));
      total_ = ui::label(c.parent, Font::BODY, theme::MUTED);
      lv_obj_set_width(total_, col_w / 2);
      lv_obj_set_style_text_align(total_, LV_TEXT_ALIGN_RIGHT, 0);
      lv_obj_set_pos(total_, col_x + col_w - col_w / 2, y + bar_h + ui::mm(1));
      y += progress_h;
    }

    // The keys: round, an icon in each, laid out in paint_keys() once the player says which it has.
    keys_x_ = col_x;
    keys_w_ = wide ? 0 : col_w;  // 0: from the left of the column; else in the middle of this width
    keys_y_ = y;
    for (int i = 0; i < KEYS; ++i) {
      lv_obj_t *k = ui::block(c.parent, i == PLAY_PAUSE ? theme::ACCENT : theme::RAISED);
      lv_obj_set_style_radius(k, LV_RADIUS_CIRCLE, 0);
      lv_obj_set_size(k, key_, key_);
      lv_obj_t *icon = ui::label(k, Font::ICON, theme::INK);
      lv_obj_set_width(icon, key_);
      lv_obj_set_style_text_align(icon, LV_TEXT_ALIGN_CENTER, 0);
      lv_obj_set_pos(icon, 0, (key_ - ui::line_height(Font::ICON)) / 2);
      lv_obj_add_flag(k, LV_OBJ_FLAG_HIDDEN);
      if (keys_on_) ui::takes_taps(k);
      keys_[i] = k;
    }
  }

  // The music step's contract: the player (`entity`, `name`), what it plays, its state, its features, the mute, the
  // track's length and where it stood when (`duration`, `position`, `position_at`), and `picture` ("step:" while
  // there is a cover). A wish of a finger comes here at once, in `state` and `muted`.
  void on_state(JsonObjectConst data) override {
    std::snprintf(entity_, sizeof(entity_), "%s", data["entity"] | "");
    playing_ = std::strcmp(data["state"] | "", "playing") == 0;
    muted_ = data["muted"] | false;
    features_ = data["features"] | 0u;
    duration_ = data["duration"] | 0.0f;
    position_ = data["position"] | 0.0f;
    position_at_ = static_cast<uint32_t>(data["position_at"] | 0.0);
    const bool spotify = std::strstr(entity_, "spotify") != nullptr;
    ui::set_text(badge_icon_, ui::icon(spotify ? ICON_SPOTIFY : ICON_MUSIC));
    ui::set_tone(badge_icon_, spotify ? Tone::GOOD : Tone::NORMAL, theme::MUTED);
    ui::set_text(badge_, data["name"] | "");
    ui::set_text(title_, data["title"] | "");
    ui::set_text(artist_, data["artist"] | "");
    if (album_) ui::set_text(album_, data["album"] | "");
    if (cover_) ui::set_picture(cover_, data["picture"] | "", tessera::Fit::COVER);
    paint_keys();
    paint_progress(epoch_);
  }

  void on_tick(uint32_t epoch) override {
    epoch_ = epoch;
    if (clock_ && epoch) ui::set_text(clock_, tessera::clock_text(epoch));
    paint_progress(epoch);
  }

  void on_tap() override {
    if (!entity_[0]) return;
    const Key key = key_at(tessera::tap_point());
    switch (key) {
      case PLAY_PAUSE:
        tessera::wish(entity_, tessera::Wish::PLAYING, playing_ ? "0" : "1");
        break;
      case PREVIOUS:
        tessera::action("media_player.media_previous_track", entity_);
        break;
      case NEXT:
        tessera::action("media_player.media_next_track", entity_);
        break;
      case VOL_DOWN:
      case VOL_UP:
        // A muted player: the first tap on a volume key takes the mute off and changes nothing else.
        if (muted_ && (features_ & VOLUME_MUTE)) tessera::wish(entity_, tessera::Wish::MUTED, "0");
        else tessera::action(key == VOL_UP ? "media_player.volume_up" : "media_player.volume_down", entity_);
        break;
      default:
        break;
    }
  }

  // Volume down held for a second and a half mutes the player, or takes the mute off.
  void on_hold() override {
    if (entity_[0] && key_at(tessera::tap_point()) == VOL_DOWN && (features_ & VOLUME_MUTE))
      tessera::wish(entity_, tessera::Wish::MUTED, muted_ ? "0" : "1");
  }

 private:
  // The size of the keys and whether the volume keys fit in a column `width` wide: five keys of 11 mm, else of 10 mm
  // (the least a finger finds in the dark), else three keys without the volume.
  void fit_keys(int width, int gap) {
    key_ = ui::mm(11);
    key_gap_ = gap;
    if (volume_on_ && 5 * key_ + 4 * key_gap_ > width) {
      key_ = ui::mm(10);
      key_gap_ = ui::mm(2);
    }
    volume_fits_ = volume_on_ && 5 * key_ + 4 * key_gap_ <= width;
    if (!volume_fits_) {
      key_ = ui::mm(11);
      key_gap_ = gap;
    }
  }

  // Which keys the player has, where they stand, and the face of each: only positions and texts change here.
  void paint_keys() {
    // A player that says nothing of its features gets the three keys every player has.
    const uint32_t f = features_ ? features_ : (PAUSE | PLAY | PREVIOUS_TRACK | NEXT_TRACK);
    const bool volume = keys_on_ && volume_fits_ && (f & (VOLUME_SET | VOLUME_STEP));
    const bool shown[KEYS] = {volume, keys_on_ && (f & PREVIOUS_TRACK), keys_on_ && (f & (PAUSE | PLAY)),
                              keys_on_ && (f & NEXT_TRACK), volume};
    const uint32_t icons[KEYS] = {muted_ ? ICON_MUTED : ICON_VOLUME_DOWN, ICON_PREVIOUS,
                                  playing_ ? ICON_PAUSE : ICON_PLAY, ICON_NEXT, ICON_VOLUME_UP};
    int count = 0;
    for (bool s : shown) count += s ? 1 : 0;
    const int row = count * key_ + (count > 1 ? (count - 1) * key_gap_ : 0);
    int x = keys_w_ ? keys_x_ + (keys_w_ - row) / 2 : keys_x_;
    for (int i = 0; i < KEYS; ++i) {
      if (!shown[i]) {
        lv_obj_add_flag(keys_[i], LV_OBJ_FLAG_HIDDEN);
        continue;
      }
      lv_obj_set_pos(keys_[i], x, keys_y_);
      lv_obj_remove_flag(keys_[i], LV_OBJ_FLAG_HIDDEN);
      ui::set_text(lv_obj_get_child(keys_[i], 0), ui::icon(icons[i]));
      x += key_ + key_gap_;
    }
  }

  // The bar and the two times: hidden for a stream without a length (a radio), painted only where they changed.
  void paint_progress(uint32_t epoch) {
    if (!bar_) return;
    const bool known = duration_ > 0;
    if (!known) {
      lv_obj_add_flag(bar_, LV_OBJ_FLAG_HIDDEN);
      lv_obj_add_flag(elapsed_, LV_OBJ_FLAG_HIDDEN);
      lv_obj_add_flag(total_, LV_OBJ_FLAG_HIDDEN);
      return;
    }
    lv_obj_remove_flag(bar_, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(elapsed_, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(total_, LV_OBJ_FLAG_HIDDEN);
    const uint32_t pos = position_now(position_, position_at_, epoch, playing_, duration_);
    const int w = progress_width(pos, duration_, bar_w_);
    if (w != fill_w_) {
      fill_w_ = w;
      lv_obj_set_width(fill_, std::max(w, 1));
      if (w > 0) lv_obj_remove_flag(fill_, LV_OBJ_FLAG_HIDDEN);
      else lv_obj_add_flag(fill_, LV_OBJ_FLAG_HIDDEN);
    }
    ui::set_text(elapsed_, duration_text(pos));
    ui::set_text(total_, duration_text(static_cast<uint32_t>(duration_)));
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

  bool keys_on_ = true, volume_on_ = true, progress_on_ = true, album_on_ = true, clock_on_ = true;
  bool volume_fits_ = true, playing_ = false, muted_ = false;
  uint32_t features_ = 0, position_at_ = 0, epoch_ = 0;
  float duration_ = 0, position_ = 0;
  int key_ = 0, key_gap_ = 0, keys_x_ = 0, keys_w_ = 0, keys_y_ = 0, bar_w_ = 0, fill_w_ = -1;
  char entity_[128] = "";
  lv_obj_t *cover_{}, *badge_icon_{}, *badge_{}, *clock_{}, *title_{}, *artist_{}, *album_{};
  lv_obj_t *bar_{}, *fill_{}, *elapsed_{}, *total_{}, *keys_[KEYS]{};
};

void Veille::setup() {
  // The ids are the savers' ids in the manifest, and their steps must be the manifest's.
  add_saver("panel", tessera::SaverStep::OWN, [this]() { return new PanelSaver(this); });
  add_saver("spotify", tessera::SaverStep::MEDIA, []() { return new SpotifySaver(); });
}

}  // namespace esphome::veille
