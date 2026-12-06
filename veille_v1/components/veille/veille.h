#pragma once
#include "esphome/core/component.h"
#include "esphome/components/smart_display/plugin_api.h"

namespace esphome::veille {

// The plugin: an ESPHome component and a tessera::Plugin. It registers its two screensavers in setup():
// "panel" (a step of its own: any entities, gathered by one sensor of Home Assistant) and "spotify" (a face of the
// music step: the cover, the title, the progress and the keys).
class Veille : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
};

}  // namespace esphome::veille
