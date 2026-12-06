# Veille

> The entities panel reads one sensor that Home Assistant makes from the entities you pick. Install the two small files
> of the `homeassistant/` folder first (step 1 below).

Two screensavers for Tessera:

- **Veille: entities**, a step of its own in the screensaver: the time, the date and up to eight Home Assistant
  entities of any kind (sensors, doors, lights, switches, thermostats, covers, locks, people, weather, players...) in
  a grid that fits the glass. An entity that is on or open lights its icon in the accent colour; smoke, a leak or a
  triggered alarm turns it red.
- **Veille: Spotify**, a face of the music step: the cover, the title, the artist and the album, a bar of where the
  track stands, and keys for previous, play and pause, next and the volume that work without waking the screen. It
  shows Spotify's mark in green for a Spotify player, and draws any other player too.

## Set up

1. In Home Assistant, copy `homeassistant/custom_templates/tessera_veille.jinja` into the `custom_templates` folder of
   your config and `homeassistant/packages/tessera_veille.yaml` into its `packages` folder (with
   `homeassistant: packages: !include_dir_named packages` in `configuration.yaml`). Restart Home Assistant once.
2. In Home Assistant, Settings, Areas, labels and zones, Labels: create the label **Tessera veille** and give it to the
   entities the panel shows (eight at most). For an order of your own, fill in the list at the top of
   `tessera_veille.jinja` instead.
3. Add the plugin to a screen in Tessera. The screen builds once.
4. In the screen's Settings, Screensaver: add the step **Veille: entities** and choose the sensor
   **Tessera veille** (`sensor.tessera_veille`) for it.
5. Open the step **Music playing**, choose your Spotify player, and under Face pick **Veille: Spotify**. Put Music
   playing before Veille: entities in the order: the music shows while it plays, the panel the rest of the time.

## Good to know

- A screensaver of a plugin reads one entity only. That is why Home Assistant gathers your entities in one sensor:
  its attributes `labels`, `values`, `icons` and `tones` hold one line per entity, and the screen draws them.
- Values come in Home Assistant's own words and language ("Open", "Ouvert"), numbers rounded to one decimal.
- The icon is the entity's own `icon` when the screen's icon set has it, else one by its domain and device class.
- The keys of the music face take a tap without waking the screen; a tap anywhere else wakes it. Hold volume down to
  mute. Previous and next show once Home Assistant reports the new track.
- The music step shows only on screens with pictures; the panel shows on every board, the CYD too.
