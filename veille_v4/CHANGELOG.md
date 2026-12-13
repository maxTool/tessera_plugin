# Changelog

## 0.5.0
- Version 4, a plugin of its own: **Glance Enriched** (`glance_enriched`), made from Glance Minimal 0.4.4 (veille_v3),
  which stays as it is. A screen may have both; it reads the same sensor of Home Assistant.
- A row of the list may carry a bar between its name and its value (design/v8, "piste à zones"): a cursor at the value
  between a low and a high value, over zones of colour. Its scale is written after a `;` in the tile's line: the low
  value, then each zone's colour and where it ends, `Salon = ; 10 blue 18 green 24 amber 28 red 30`; or one colour
  that fills up to the cursor, `Light = #amber ; 0..1000`. The zone the value is in shows whole, the others toned
  down; the icon takes its colour. Six colours (white, amber, blue, green, purple, red), five zones at most.

## 0.4.4
- Typography of design/v6: in each row the number large and its unit small ("21,5" and "°C") on one base line, as
  the temperature of the weather; the names, the weekday, the weather's words and the band's badge in small capitals,
  slightly spaced, in grey; the date in white.
- Every line lines up on its base line: the name and the value of a row, the weather, the weekday and the date under
  the large time.
- The music band: "SPOTIFY · ARTIST" on its first line, the title under it on up to two lines instead of one line cut
  with dots.

## 0.4.3
- Up to nine entities instead of six. The first six of the list show as before; entities 7 to 9 show only while
  active or in alert (an update available, a door left open), after the six others, as many as the height holds
  (on the 4B: 7 while the music plays, 8 with the weather, 9 without). The list **Tiles, in order** takes nine
  lines: put at 7 to 9 the entities that should show only when needed.
- Copy `tessera_veille.jinja` to Home Assistant again (it now sends nine entities), keeping your settings.

## 0.4.2
- Hide a tile by state: a rule `; condition H` in the tile's line, for example
  `Core = mdi:package-up Core #white/red ; inactive H`: the tile shows only while an update is available, and the
  others take its place the rest of the time. Nothing to change in Home Assistant.

## 0.4.1
- New name and new id: **Glance Minimal** (`glance_enriched`), instead of Veille (`veille`), an id it shared with veille_v2.
  The two are now two plugins that a screen may have side by side. Tessera sees a new plugin: remove Veille from the
  screen, add Glance Minimal with its link, add the step **Glance Minimal** to the screensaver again and fill in its options. Nothing
  to change in Home Assistant (the sensor keeps its name).

## 0.4.0
- Version 3, the "Minimal" look of design/v5 (track D), beside version 2: the entities as a list, one row each (icon,
  name, value at the right, a hairline between rows), all values of one size; no tile grounds by default; the time,
  the date and the words in white by default.
- A compact music band: "Spotify" and the times ("47:28 / 1:50:25") on its first line, the title then the artist
  under them, a thin bar across it, the keys; long titles of podcasts no longer cut the artist away.
- The list **Tiles, in order** comes filled with `1 =` to `6 =`, without colours.

## 0.3.1
- The values of narrow cells take the largest font that fits, as the wide ones do (no more small values in high
  cells), and the cells of a row share one size of value.
- A calendar carrying the label shows its next event on two lines: the day and the time above ("16:00" today,
  "Demain 16:00", "mer. 9 16:00"), its text under them. Copy `homeassistant/custom_templates/tessera_veille.jinja`
  again.

## 0.3.0
- Colours by state: at the end of a tile's line, rules `; condition #text/ground`, the first that holds winning.
  Conditions: a limit on the value (`>25`, `<18`, `>=`, `<=`), `active`, `inactive`, `alert`, or an exact text
  (`=Done`). For example `Living room = #amber ; >25 #red ; <18 #blue`, or `Core = ; active #white/red` for an update
  available. Nothing to change in Home Assistant.

## 0.2.9
- The list **Tiles, in order** comes filled in: `1 = #amber/blue` to `6 = #amber/blue`, the six entities in Home
  Assistant's order, amber text on a blue ground, ready to be moved. A list already filled in by hand stays as it is.

## 0.2.8
- The tiles are reordered in Tessera: the six fields **Entity 1** to **Entity 6** become one list **Tiles, in order**,
  whose lines are dragged. Each line names the entity (its Home Assistant name, its beginning or its number), then
  after `=` its icon, name and colours: "Living room = mdi:sofa Lounge #amber/blue".
- To do after the update: the old fields Entity 1 to 6 are no longer read; copy their settings into the list, one line
  a tile.

## 0.2.7
- Three more tile grounds: a green, purple and red tint, in the option **Tile ground** and at the end of a tile's
  field ("#white/green", "#/purple", "#amber/red"). Before, these words left the ground as it was.

## 0.2.6
- Colours for each tile, without touching Home Assistant: at the end of the tile's field in **Names, icons and
  colours**, "#amber/blue" (text then ground), "#green" (text alone) or "#/none" (ground alone). Without one, the
  group Colours of the step holds, as before.
- The cover is fetched from `http://127.0.0.1:8123` by default (Home Assistant in plain HTTP at home, the most common
  case, reverse proxy or Nabu Casa included): macro `veille_base_url()` of `tessera_veille.jinja`. When Home Assistant
  serves HTTPS itself, put `https://127.0.0.1:8123` back there.

## 0.2.5
- A **Colours** group in the options of Veille: page: the **Clock colour** (already there), the **Weekday and date
  colour**, the **Tile ground** (dark
  grey, grey, blue tint, amber tint or none) and the **Entity text colour** (white, amber, blue, green, purple or
  red). The defaults keep the page as it was. Nothing to change in Home Assistant.
- The option **Volume keys** is gone (a screensaver has 12 options at most): volume down and up show whenever the
  player lets its volume be set.

## 0.2.4
- The time always stands in the middle, with the music too: the weather at its left (its icon over the temperature),
  the weekday and the date at its right. Without music, under the large time, the weather at the left and the date at
  the right of one line. Copy both files of `homeassistant/` again: `weather` now also carries the humidity and the
  wind, for later.
- Your own icons for the entities: write an icon of Tessera's set in front of the name in **Names and icons**
  ("mdi:sofa Living room", or "mdi:sofa" alone to keep Home Assistant's name). The icon an entity has in Home
  Assistant now works for every icon of the set too.
- A low cell takes a smaller value, so the value and its name always fit its height.

## 0.2.3
- The weather always shows, with the music or without, on one line beside the time: its icon in the colour of its
  state (amber for the sun and the storm, purple for a clear night, blue for the rain, white for the clouds, the snow
  and the wind, red for the exceptional), the temperature and short words. A weather entity no longer takes one of the
  six places. Copy both files of `homeassistant/` again: the sensor sends the new attribute `weather`.
- The cells follow the number of entities: one, two or three rows, each across the whole width (five: three, then two
  wider ones), in the proportions that suit their number.

## 0.2.2
- Your own names for the entities, in the screensaver's options: **Entity names** shows or hides every name under the
  values, and under **Custom names** each entity (1 to 6, in their order on the glass) takes a name of your own, or a
  dash (-) for none. An empty field keeps the name in Home Assistant. A value without a name stands in the middle of
  its cell.
- A margin of 1 mm at the edge of the glass instead of 5: the least that keeps everything on the glass while the
  screen moves the screensaver against burn-in. More room for the time, the entities and the band.

## 0.2.1
- The time stands on two flip cards, as Tessera's flip clock: the hours and the minutes each on a card, a hinge
  across them and a dot between them that blinks with the seconds. Large in the middle without music, at the top left
  with it.
- New option **Clock colour**: amber (the default), white, blue, green, purple or red, the softest at night.

## 0.2.0
- One screensaver page instead of two: the time and the date, up to six entities and, while Spotify plays or pauses,
  a band at the bottom with the title and the artist, where the track stands, and keys for volume down, previous, play
  and pause, next and volume up that work without waking the screen. Without music the time takes large digits and the
  entities the rest of the glass. Drawn for the Waveshare ESP32-S3-Touch-LCD-4B (480x480); other screens get the same
  page in proportion.
- The separate Veille: Spotify face and the Veille: entities step are gone: add the step **Veille: page** instead.
- The sensor of `homeassistant/` now also follows the Spotify player (`player` and the `media_*` attributes): copy both
  files again. At most six entities.
- The cover of the track, through the new image `image.tessera_veille_pochette` of the package (README, "Set up"):
  a step of its own may show Home Assistant's own pictures only. Without a cover, the mark of the music.

## 0.1.0
- First version: two screensavers. Veille: entities shows the time, the date and up to eight Home Assistant entities
  of any kind, gathered by the sensor of `homeassistant/packages/tessera_veille.yaml`. Veille: Spotify is a face of the
  music step with the cover, the progress and keys for previous, play, next and the volume.
- Before adding it: install the two files of `homeassistant/` and label your entities (README, "Set up").
