#pragma once
// The icons the panel draws, by their Material Design Icons name: the names the Home Assistant template
// (homeassistant/custom_templates/tessera_veille.jinja) sends, and the most common `icon` an entity is given.
// Each codepoint is one of Tessera's icon set (components/smart_display/tile_icon_names.h in the Tessera repository):
// the screen's icon font holds only that set, so a name outside this table falls back to a generic icon.
#include <cstdint>
#include <cstring>

namespace esphome::veille {

struct NamedIcon {
  const char *name;
  uint32_t codepoint;
};

inline constexpr NamedIcon ICONS[] = {
    // Climate and air
    {"thermometer", 0xF050F}, {"water-percent", 0xF058E}, {"thermostat", 0xF0393}, {"radiator", 0xF0438},
    {"fire", 0xF0238}, {"snowflake", 0xF0717}, {"air-conditioner", 0xF001B}, {"heat-pump", 0xF1A43},
    {"fan", 0xF0210}, {"fan-off", 0xF081D}, {"molecule-co2", 0xF07E4}, {"air-filter", 0xF0D43}, {"gauge", 0xF029A},
    // Energy
    {"flash", 0xF0241}, {"lightning-bolt", 0xF140B}, {"solar-power", 0xF0A72}, {"transmission-tower", 0xF0D3E},
    {"battery", 0xF0079}, {"battery-50", 0xF007E}, {"battery-alert", 0xF0083}, {"power-plug", 0xF06A5},
    {"power-plug-off", 0xF06A6}, {"leaf", 0xF032A},
    // Lights and switches
    {"lightbulb", 0xF0335}, {"lightbulb-group", 0xF1253}, {"ceiling-light", 0xF0769}, {"lamp", 0xF06B5},
    {"floor-lamp", 0xF08DD}, {"led-strip-variant", 0xF1051}, {"toggle-switch", 0xF0521},
    // Openings, security, presence
    {"door-open", 0xF081C}, {"door-closed", 0xF081B}, {"window-open", 0xF05B1}, {"window-closed", 0xF05AE},
    {"garage", 0xF06D9}, {"garage-open", 0xF06DA}, {"blinds", 0xF00AC}, {"window-shutter", 0xF111C},
    {"window-shutter-open", 0xF111E}, {"lock", 0xF033E}, {"lock-open", 0xF033F}, {"shield-home", 0xF068A},
    {"shield-off", 0xF099E}, {"motion-sensor", 0xF0D91}, {"smoke-detector", 0xF0392}, {"water", 0xF058C},
    {"water-alert", 0xF1502}, {"alert-circle", 0xF0028}, {"bell", 0xF009A}, {"eye", 0xF0208},
    {"account", 0xF0004}, {"home-account", 0xF0826}, {"home", 0xF02DC},
    // Weather and sky
    {"weather-sunny", 0xF0599}, {"weather-partly-cloudy", 0xF0595}, {"weather-cloudy", 0xF0590},
    {"weather-rainy", 0xF0597}, {"weather-pouring", 0xF0596}, {"weather-snowy", 0xF0598},
    {"weather-night", 0xF0594}, {"weather-fog", 0xF0591}, {"weather-windy", 0xF059D},
    {"weather-lightning", 0xF0593}, {"sun-wireless", 0xF17FE},
    // Media and devices
    {"speaker", 0xF04C3}, {"music", 0xF075A}, {"spotify", 0xF04C7}, {"television", 0xF0502}, {"cast", 0xF0118},
    {"robot-vacuum", 0xF070D}, {"car", 0xF010B}, {"wifi", 0xF05A9}, {"monitor", 0xF0379},
    // Time
    {"calendar", 0xF00ED}, {"clock-outline", 0xF0150}, {"timer-outline", 0xF051B},
};

// The icon used for a name outside the table.
inline constexpr uint32_t ICON_FALLBACK = 0xF029A;  // gauge

// The codepoint of an icon by its name, with or without Home Assistant's "mdi:" in front.
inline uint32_t icon_by_name(const char *name) {
  if (!name || !*name) return ICON_FALLBACK;
  if (std::strncmp(name, "mdi:", 4) == 0) name += 4;
  for (const auto &icon : ICONS)
    if (std::strcmp(icon.name, name) == 0) return icon.codepoint;
  return ICON_FALLBACK;
}

}  // namespace esphome::veille
