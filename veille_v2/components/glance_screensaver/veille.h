#pragma once
#include "esphome/core/component.h"
#include "esphome/components/smart_display/plugin_api.h"

namespace esphome::glance_screensaver {

// The plugin: an ESPHome component and a tessera::Plugin. It registers its screensaver in setup(): "page", a step of
// its own that shows the time, the date, up to six entities and the Spotify player with its keys, all from one sensor
// of Home Assistant.
class Veille : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
};

}  // namespace esphome::glance_screensaver
