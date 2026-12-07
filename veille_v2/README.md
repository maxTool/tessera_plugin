# Veille

> The page reads one sensor that Home Assistant makes from the entities you pick and your Spotify player. Install the
> two small files of the `homeassistant/` folder first (step 1 below).

One screensaver page for Tessera, **Veille: page**, a step of its own in the screensaver:

![While Spotify plays: the weather, the time and the date, five entities and the band of the music](preview/page_lecture.png) ![Without music: the time in large digits, the weather and the date under it, six entities](preview/page_sans_musique.png)

*On a Waveshare ESP32-S3-Touch-LCD-4B (480x480): while Spotify plays, and without music.*

- **The weather**, always, at the left of the time: an icon in the colour of its state and the temperature (with short
  words under the large time, without music). The weather entity carrying the label (or the first of Home Assistant) gives it.
- **The time**, always in the middle, **and the weekday and the date** at its right: the time on two flip cards, in the colour of the option **Clock colour**
  (amber, white, blue, green, purple or red).
- **Up to six Home Assistant entities** of any kind (sensors, weather, lights, doors, switches, thermostats, covers,
  locks, people...), two rows of three. An entity that is on or open lights its icon in the accent colour; smoke, a
  leak or a triggered alarm turns it red. Their names and icons are Home Assistant's, or your own with their colours: see [Icons and colours](#icons-and-colours).
- **Colours of your choice** for the time, the weekday and the date, the tiles' text and ground, for all tiles or
  tile by tile: see [Icons and colours](#icons-and-colours).
- **Spotify**, while it plays or pauses: a band at the bottom with the cover, the title and the artist, a bar of where the track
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
   The package also makes the image **Tessera veille pochette** (`image.tessera_veille_pochette`), which copies the
   player's cover so the screen may show it. It fetches the cover from Home Assistant itself, at the address of the
   macro `veille_base_url()` at the top of `tessera_veille.jinja`, the one place to set it:
   - Home Assistant in plain HTTP at home, HTTPS by a reverse proxy (NGINX, Caddy, Cloudflare...) or Nabu Casa, or
     no HTTPS at all: `http://127.0.0.1:8123`, the default;
   - Home Assistant serves HTTPS itself (`ssl_certificate` in the `http:` section of `configuration.yaml`):
     `https://127.0.0.1:8123` (`verify_ssl: false` of the image takes a certificate made for your domain name, not
     for 127.0.0.1);
   - as a last resort, your outside address, such as `https://ha.example.org` (it needs your DNS and your router to
     loop back).
4. Add the plugin to a screen in Tessera. The screen builds once.
5. In the screen's Settings, Screensaver: add the step **Veille: page** and choose the sensor **Tessera veille**
   (`sensor.tessera_veille`) for it.

## Icons and colours

Everything is set in Tessera, in the options of the step **Veille: page** (the screen's Settings, Screensaver): nothing
to change in Home Assistant.

### For all tiles: the group Colours

| Option | Choices | Default |
|---|---|---|
| **Clock colour** | amber, white, blue, green, purple, red | amber |
| **Weekday and date colour** | white, amber, blue, green, purple, red | white (the date in grey) |
| **Tile ground** | dark grey (card), grey, blue, amber, green, purple or red tint, none | dark grey |
| **Entity text colour** (value and name) | white, amber, blue, green, purple, red | white (the name in grey) |

The option **Colours**, outside the group, colours the icon of an entity that is on or open (accent) or in alert (red).

### Tile by tile: the group Names, icons and colours

The fields **Entity 1** to **Entity 6** (`name_1` to `name_6`) follow the order of the tiles on the glass, left to
right, row by row. Each is written as follows, every part optional:

```text
mdi:<icon> <name> #<text>/<ground>
```

| Field | Result |
|---|---|
| *(empty)* | Home Assistant's name and icon, the colours of the group Colours |
| `Living room` | the name "Living room" |
| `mdi:sofa Living room` | the sofa icon and the name "Living room" |
| `mdi:sofa` | the sofa icon, Home Assistant's name |
| `-` | no name (the value alone) |
| `mdi:sofa Living room #amber/blue` | icon, name, amber text on a blue ground |
| `Garage #green` | green text, the ground of the group Colours |
| `#/none` | no ground, everything else as it was |
| `- #red` | no name, the value in red |

- **Icons**: the 359 of Tessera's set, drawn with their names in
  [the list of icons](https://github.com/maxTool/tessera_plugin/blob/main/docs/ICONES.md) (in French). The `mdi:` prefix
  is needed in this field; an icon outside the list keeps the entity's own.
- **Text colours**: white, amber, blue, green, purple, red. **Grounds**: card, grey, blue, amber, green, purple, red,
  none. The French words work too (blanc, ambre, bleu, vert, violet, rouge; carte, gris, aucun), in any case. For
  example: `mdi:sofa Living room #white/green`.
- The `#` comes last, after a space; a `#` inside a name ("Room #2") is part of the name.
- An alert keeps its red value, and the icon its state colour, whatever colour is chosen.

### Readability

These are colours of Tessera's theme, dark behind light words, not a free colour picker: a plugin cannot write a colour
of its own. White text stays very readable on every ground; the least readable pairs are purple and red on a blue,
amber or green tint, and blue on an amber tint. The green, purple and red tints are the theme's bright colours at
30 % over the black glass (the theme has no dark tint of them).

## Good to know

- A screensaver of a plugin reads one entity only. That is why Home Assistant gathers everything in one sensor: its
  attributes `labels`, `values`, `icons` and `tones` hold one line per entity, and `player` and the `media_*`
  attributes the Spotify player.
- Values come in Home Assistant's own words and language ("Open", "Ouvert"), numbers rounded to one decimal.
- The icon is the entity's own `icon` when the screen's icon set has it, else one by its domain and device class.
- The keys take a tap without waking the screen; a tap anywhere else wakes it. Hold volume down to mute. Play and
  pause change their face once Home Assistant reports the new state, a moment after the tap.
- The cover: a step of its own may show only Home Assistant's own pictures of its entity, and Spotify's cover
  (`/api/media_player_proxy/...`) is not one. The image `image.tessera_veille_pochette` copies it, and the sensor
  sends the image's access token in two halves (`cover_a`, `cover_b`: an attribute stops at 48 characters on its way
  to the screen). The image's token changes about every 5 minutes, so the screen fetches the same cover again then.
  Without a cover (no player, a radio, a board without pictures such as the CYD) the place shows the mark of the
  music.
- To check the cover in Home Assistant: Developer tools, States. `image.tessera_veille_pochette` shows the cover while
  Spotify plays; `sensor.tessera_veille` has `cover_a` and `cover_b` filled in (32 characters each) while it plays
  or pauses, empty otherwise.
- Updating from 0.1.0: copy both files of `homeassistant/` again, then replace the steps Veille: entities and Music
  playing with its face Veille: Spotify by the one step Veille: page.
