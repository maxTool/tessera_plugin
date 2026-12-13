# Glance Enriched

> The page reads one sensor that Home Assistant makes from the entities you pick and your Spotify player. Install the
> two small files of the `homeassistant/` folder first (step 1 below).

One screensaver page for Tessera, **Glance Enriched**, a step of its own in the screensaver. Version 4, made from
Glance Minimal (`veille_v3/`, which stays as it is): the same list of entities, without grounds, and the compact
music band; and a row may carry **a bar with a cursor** between a low and a high value, over zones of colour you
choose (`design/v8`, "piste à zones"): for a temperature, a humidity, a light level.

![While Spotify plays: the weather, the time and the date, bars for the temperature, the humidity and the light, two plain rows and the band of the music](preview/page_lecture.png) ![Without music: the time in large digits, the weather and the date under it, four rows with a bar and two plain rows](preview/page_sans_musique.png)

*On a Waveshare ESP32-S3-Touch-LCD-4B (480x480): while Spotify plays, and without music.*

- **The weather**, always, at the left of the time: an icon in the colour of its state and the temperature (with short
  words under the large time, without music). The weather entity carrying the label (or the first of Home Assistant) gives it.
- **The time**, always in the middle, **and the weekday and the date** at its right: the time on two flip cards, in the colour of the option **Clock colour**
  (amber, white, blue, green, purple or red).
- **Up to nine Home Assistant entities** of any kind (sensors, weather, lights, doors, switches, thermostats, covers,
  locks, people...), as a list: a row each, the icon and the name at the left, the value at the right. Entities 1 to 6 of the list always show;
  entities 7 to 9 show only while active or in alert (an update available, a door left open...), after the six
  others, the rows a little tighter. On the 4B the height holds 7 while the music plays, 8 with the weather's line,
  9 without. An entity that is on or open lights its icon in the accent colour; smoke, a
  leak or a triggered alarm turns it red. Their names and icons are Home Assistant's, or your own with their colours, in the order you choose: see [Icons and colours](#icons-and-colours).
- **A bar on a row**, for an entity with a number: the cursor at the value between a low and a high value, over zones
  whose colours and limits you write (blue when cold, green, amber, red when hot), or a bar of one colour that fills up
  to the cursor: see [A bar on a row](#a-bar-on-a-row).
- **Colours of your choice** for the time, the weekday and the date, the tiles' text and ground, for all tiles or
  tile by tile: see [Icons and colours](#icons-and-colours).
- **Spotify**, while it plays or pauses: a compact band at the bottom with the cover, "SPOTIFY · ARTIST" and the times, the
  title under them on up to two lines, a thin bar of where the track stands, and five keys that work without waking the screen: volume down, previous, play and
  pause, next, volume up. When nothing plays the band goes, the time takes large digits and the entities the rest of
  the glass.

Drawn for the Waveshare ESP32-S3-Touch-LCD-4B (480x480, `design/v1` of this repository). Other screens get the same
page in proportion; on a small one (the CYD) the band of the music takes the glass alone while it plays.

The type follows `design/v6`: numbers large and their units small on one base line ("21,5 °C"), the values in white,
the names, the weekday and the weather's words in small grey capitals, slightly spaced.

## Set up

1. In Home Assistant, copy `homeassistant/custom_templates/tessera_veille.jinja` into the `custom_templates` folder of
   your config and `homeassistant/packages/tessera_veille.yaml` into its `packages` folder (with
   `homeassistant: packages: !include_dir_named packages` in `configuration.yaml`). Restart Home Assistant once.
2. In Home Assistant, Settings, Areas, labels and zones, Labels: create the label **Tessera veille** and give it to the
   entities the page shows (nine at most). For an order of your own, fill in the list at the top of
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
5. In the screen's Settings, Screensaver: add the step **Glance Enriched** and choose the sensor **Tessera veille**
   (`sensor.tessera_veille`) for it.

## Icons and colours

Everything is set in Tessera, in the options of the step **Glance Enriched** (the screen's Settings, Screensaver): nothing
to change in Home Assistant.

### For all tiles: the group Colours

| Option | Choices | Default |
|---|---|---|
| **Clock colour** | amber, white, blue, green, purple, red | white |
| **Weekday and date colour** | white, amber, blue, green, purple, red | white (the weekday in grey) |
| **Tile ground** | dark grey (card), grey, blue, amber, green, purple or red tint, none | none |
| **Entity text colour** (value and name) | white, amber, blue, green, purple, red | white (the name and the unit in grey) |

The option **Colours**, outside the group, colours the icon of an entity that is on or open (accent) or in alert (red).

### Tile by tile, and their order: the list Tiles

In the group **Names, icons and colours**, the list **Tiles, in order** has one line a tile, in the order of the screen
(left to right, row by row). **Drag the lines to reorder the tiles.** Each line is written:

```text
<entity> = mdi:<icon> <name> #<text>/<ground>
```

- **`<entity>`** names the entity by its name in Home Assistant, whole, its beginning or a word of it, any case
  (`Living room`, `dns queries`, `Door`, `Core` for "Home Assistant Core"), or by its number in Home Assistant's order (`1` to `6`, the order of the screen while the
  list is empty). The whole name comes before a beginning, and a beginning before a word: "DNS queries" is that
  entity even when "DNS queries blocked" exists.
- After **`=`**, everything is optional: the icon, the name shown, the colours, then rules of colour by state
  (below). A line without `=` only moves the tile.
- The entities without a line follow, in Home Assistant's order; a line that names no entity is left out.
- **The list comes filled in** with nine lines, `1 =` to `9 =`: the nine entities in Home Assistant's order, without
  colours, ready to be moved. The number follows its entity when its line
  moves. (The plugin cannot write your entities' names in the list: Tessera does not give it the label's entities.)
- **To change a line**, Tessera's editor cannot edit it in place: take it off (×), type the new one in the add field,
  then drag it to its place.

| Line | Result |
|---|---|
| `Living room` | the Living room tile at this place, nothing else changed |
| `Living room = Lounge` | the name "Lounge" |
| `Living room = mdi:sofa Lounge` | the sofa icon and the name "Lounge" |
| `Living room = mdi:sofa` | the sofa icon, Home Assistant's name |
| `Living room = -` | no name (the value alone) |
| `Living room = mdi:sofa Lounge #amber/blue` | icon, name, amber text on a blue ground |
| `Garage = #green` | green text, the ground of the group Colours |
| `3 = #/none` | Home Assistant's 3rd entity, no ground |
| `Door = - #red` | no name, the value in red |

### Colours by state

After the line's colours, **rules** separated by `;` change the tile's colours by the entity. Each is written
`condition #text/ground`; the first that holds wins, and it only replaces what it names (a rule `#red` keeps the
ground).

| Condition | Holds when |
|---|---|
| `>25`, `<18`, `>=25`, `<=-2` | the number the value starts with ("21,5 °C" is 21.5) passes the limit |
| `active` / `inactive` | the entity is active (on, open, at home, playing, an update available...), or not |
| `alert` | the entity is in alert (smoke, a leak, a triggered alarm) |
| `=Done` | the value shown is exactly that text (any case) |

Examples:

```text
Living room = mdi:sofa Lounge #amber ; >25 #red ; <18 #blue
Humidity = ; >70 #white/blue ; <30 #white/amber
Core = mdi:package-up Core ; active #white/red
Supervisor = mdi:package-up Supervisor ; active #white/red
OS = mdi:package-up OS ; active #white/red
```

- The three `update.home_assistant_…_update` lines (Core, Supervisor, OS) turn the tile red as soon as an update is
  available: an `update` entity is then "active".
- The colour changes as soon as Home Assistant updates the entity.
- The French words work too (`actif`, `inactif`, `alerte`). `=text` compares the text Home Assistant shows in your
  language ("Update available", not `on`).
- A line holds 64 characters at most: with several rules, shorten the entity's name (its beginning is enough) or use
  its number. A rule it cannot read is left out.

### Hiding a tile by state

A rule may also **hide** the tile: `condition H` (or `hide`), instead of the colours. While the condition holds, the
tile leaves the glass and the others share its place; it comes back, with its line's colours, as soon as it no longer
holds.

```text
Core = mdi:package-up Core #white/red ; inactive H
Supervisor = mdi:package-up #white/red ; inactive H
OS = mdi:package-up OS #white/red ; inactive H
Calendar = ; =No events H
```

- The Core, Supervisor and OS tiles show only while an update is available, white on red to catch the eye.
- Every condition works (`inactive`, `<10`, `=text`...), and the first rule that holds wins: a colour rule before
  `H` can keep the tile on the glass.
- When every tile is hidden, the place stays empty, without a message.

- **Icons**: the 359 of Tessera's set, drawn with their names in
  [the list of icons](https://github.com/maxTool/tessera_plugin/blob/main/docs/ICONES.md) (in French). The `mdi:` prefix
  is needed in this field; an icon outside the list keeps the entity's own.
- **Text colours**: white, amber, blue, green, purple, red. **Grounds**: card, grey, blue, amber, green, purple, red,
  none. The French words work too (blanc, ambre, bleu, vert, violet, rouge; carte, gris, aucun), in any case. For
  example: `mdi:sofa Living room #white/green`.
- The `#` comes last, after a space; a `#` inside a name ("Room #2") is part of the name.
- An alert keeps its red value, and the icon its state colour, whatever colour is chosen.

### A bar on a row

A line of the list **Tiles** may end with a **scale**, after a `;`: the row then shows a bar between its name and its
value, the cursor at the value. Write the low value, then each zone's colour and the value where it ends; the last
zone ends at the high value.

```text
Living room = ; 10 blue 18 green 24 amber 28 red 30
Humidity = ; 0 amber 30 green 60 amber 70 red 100
Light = #amber ; 0..1000
```

- **Living room**: blue from 10 to 18 °C, green to 24, amber to 28, red to 30. **Humidity**: amber when dry (under
  30 %), green to 60, amber to 70, red above.
- **Light**: `low..high` makes a bar of **one colour**, the line's (`#amber`; blue without one), which fills up to the
  cursor; no zones.
- The zone the value is in shows in its whole colour, the others toned down, and the row's icon takes its colour. A
  value off the scale holds the cursor at its end, in the first or the last zone.
- Colours: white, amber, blue, green, purple, red (or blanc, ambre, bleu, vert, violet, rouge), any case; five zones
  at most, the limits going up. A scale that does not read (a colour it does not know, a limit that goes down) leaves
  the row without a bar.
- A line is 64 characters at most: the scale is short on purpose. Icons and names still work before it
  (`Living room = mdi:sofa Lounge ; 10 blue 18 green 24 amber 28 red 30`). In a row with a bar the words stay white
  and the icon takes the zone's colour: a text colour written in the line or by a rule gives way to the zones; a
  ground and a rule `H` (hide) still work.
- The bars of the rows share their columns: they start after the widest name and end before the widest value.
- The value must start with a number (`21,5 °C`, `54 %`, `320 lx`); a value without one shows its row without a bar.

### Readability

These are colours of Tessera's theme, dark behind light words, not a free colour picker: a plugin cannot write a colour
of its own. White text stays very readable on every ground; the least readable pairs are purple and red on a blue,
amber or green tint, and blue on an amber tint. The green, purple and red tints are the theme's bright colours at
30 % over the black glass (the theme has no dark tint of them).

## Good to know

- A **calendar** (`calendar.*`) carrying the label shows its next event on two lines: the day and the time above
  ("16:00" today, "Demain 16:00", "mer. 9 16:00", the day alone for a whole day), its text under them; "Aucun RDV"
  without one. No sensor of your own needed.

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
  playing with its face Veille: Spotify by the one step Glance Enriched.
