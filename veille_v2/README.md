# Veille

> The page reads one sensor that Home Assistant makes from the entities you pick and your Spotify player. Install the
> two small files of the `homeassistant/` folder first (step 1 below).

One screensaver page for Tessera, **Veille: page**, a step of its own in the screensaver:

- **The time and the date**, at the top.
- **Up to six Home Assistant entities** of any kind (sensors, weather, lights, doors, switches, thermostats, covers,
  locks, people...), two rows of three. An entity that is on or open lights its icon in the accent colour; smoke, a
  leak or a triggered alarm turns it red.
- **Spotify**, while it plays or pauses: a band at the bottom with the title and the artist, a bar of where the track
  stands between its two times, and five keys that work without waking the screen: volume down, previous, play and
  pause, next, volume up. When nothing plays the band goes, the time takes large digits and the entities the rest of
  the glass.

Drawn for the Waveshare ESP32-S3-Touch-LCD-4B (480x480, `design/v1` of this repository). Other screens get the same
page in proportion; on a small one (the CYD) the band of the music takes the glass alone while it plays.

## Set up

1. In Home Assistant, copy `homeassistant/custom_templates/tessera_veille.jinja` into the `custom_templates` folder of
   your config and `homeassistant/packages/tessera_veille.yaml` into its `packages` folder (with
   `homeassistant: packages: !include_dir_named packages` in `configuration.yaml`). Restart Home Assistant once.
2. In Home Assistant, Settings, Areas, labels and zones, Labels: create the label **Tessera veille** and give it to the
   entities the page shows (six at most). For an order of your own, fill in the list at the top of
   `tessera_veille.jinja` instead.
3. The band follows the first `media_player` whose id holds `spotify`. For another player, fill in `lecteur` in the
   macro `veille_lecteur()` of `tessera_veille.jinja`.
4. Add the plugin to a screen in Tessera. The screen builds once.
5. In the screen's Settings, Screensaver: add the step **Veille: page** and choose the sensor **Tessera veille**
   (`sensor.tessera_veille`) for it.

## Good to know

- A screensaver of a plugin reads one entity only. That is why Home Assistant gathers everything in one sensor: its
  attributes `labels`, `values`, `icons` and `tones` hold one line per entity, and `player` and the `media_*`
  attributes the Spotify player.
- Values come in Home Assistant's own words and language ("Open", "Ouvert"), numbers rounded to one decimal.
- The icon is the entity's own `icon` when the screen's icon set has it, else one by its domain and device class.
- The keys take a tap without waking the screen; a tap anywhere else wakes it. Hold volume down to mute. Play and
  pause change their face once Home Assistant reports the new state, a moment after the tap.
- No cover yet: a step of its own cannot follow a player's cover in Tessera 0.4.113, so its place shows the mark of the
  music.
- Updating from 0.1.0: copy both files of `homeassistant/` again, then replace the steps Veille: entities and Music
  playing with its face Veille: Spotify by the one step Veille: page.
