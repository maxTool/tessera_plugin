# Glance: screensaver plugins for Tessera, one folder each

This repository holds screensaver plugins for Tessera, the ESP32 touch screens for Home Assistant. Each folder
`veille_v<N>/` is one complete plugin: `veille_v1/` is Veille (id `veille`, kept as it was), `veille_v2/` is
**Glance Screensaver** (id `glance_screensaver`, component `components/glance_screensaver/`) and `veille_v3/` is
**Glance Minimal** (id `glance_minimal`, component `components/glance_minimal/`); `veille_v4/` is **Glance Enriched**
(id `glance_enriched`, component `components/glance_enriched/`, from 0.5.0). They were all `veille` until
0.3.1 and 0.4.0; each id is now fixed for good. Its rules, its docs and
its tools live in the plugins repository: clone it beside this one, then read its AGENTS.md before you change
anything.

```sh
git clone https://github.com/MaxGramser/tessera-plugins ../tessera-plugins
```

- The rules and the order to read the docs in: `../tessera-plugins/AGENTS.md`.
- The newest version is `veille_v2/` (one page: entities and Spotify, design `design/v1/` track A for the Waveshare
  ESP32-S3-Touch-LCD-4B, the time on flip cards of `design/v2/`, the rows of cells and the weather of `design/v3/` track A, the time in the middle and the icons of `design/v4/`). `veille_v1/` stays as it was.
- `veille_v3/` (0.4.0, made from veille_v2 0.3.1) is the "Minimal" look of `design/v5/` track D: the entities as a list
  (`place_list`, `CellKind::ROW`), the compact music band, white words and no grounds by default. It grows beside
  `veille_v2/`: a change made to one is not in the other until someone carries it over. The rules below hold for both
  folders (check, tests, bench, README visuals, `icons.h` and `tools/icones.py`).
- `veille_v4/` (0.5.0, made from veille_v3 0.4.4) is **Glance Enriched**: the list of v3, and a row may carry a bar with
  a cursor over zones of colour (`design/v8/`, "piste à zones"), written as a scale after a `;` in the tile's line
  (`10 bleu 18 vert 24 ambre 28 rouge 30`, or `0..1000` for one colour; `bar_of`, `paint_bar`). It grows beside
  `veille_v3/` as v3 does beside v2, and the same rules hold for it. Its README visuals: `saver-1-*-dark.png` to
  `veille_v4/preview/page_lecture.png`, `saver-2-*-dark.png` (the bars without music) to
  `veille_v4/preview/page_sans_musique.png`.
- Check a version, after every change: `python3 ../tessera-plugins/tools/check.py veille_v2` (must print
  `veille_v2: ok`).
- Unit tests of the logic without LVGL: `veille_v2/tests/test_logic.cpp` (command in its first lines). In v2 they
  hold the layout to the dimensions of `design/v1/cotes.md` and, for the time, `design/v2/cotes.md`.
- See what it draws: `python3 ../tessera-plugins/tools/preview.py veille_v2 --board waveshare4b --strict`
  (`--setup` once first; `../tessera-plugins/docs/PREVIEW.md`), then `tools/store_image.py veille_v2` for `store.png`.
- Every time what the page draws changes: copy the bench's new pictures over the README's visuals
  (`veille_v2/.preview/waveshare4b/saver-1-*-dark.png` to `veille_v2/preview/page_lecture.png`, `saver-3-*-dark.png` to
  `veille_v2/preview/page_sans_musique.png`, shown at the top of `README.md` and `README.fr.md`), with `store.png`, in
  the same commit.
- The section "Icons and colours" of `veille_v2/README.md` and "Icônes et couleurs" of `veille_v2/README.fr.md` is how
  a person sets icons and colours: update both in the same commit whenever an option, a colour, a ground or the
  writing of the lines of the list `tiles` changes.
- The Home Assistant side (the sensor the page reads) is in `veille_v2/homeassistant/`: keep its attribute names
  (`labels`, `values`, `icons`, `tones`, `weather`, `player`, `media_*`, `cover_a`, `cover_b`) and the image
  `image.tessera_veille_pochette` (its id is in `COVER_PATH` of `veille_logic.h`) in step with the manifest and
  `PageSaver::on_state`,
  and every icon name it sends in `components/glance_screensaver/icons.h` (`components/glance_minimal/icons.h` in v3).
- The list of icons for people, `docs/ICONES.md` and its sheets `docs/icones/*.svg`, is made by `tools/icones.py` from
  `veille_v2/components/glance_screensaver/icons.h` (command in its first lines): run it again whenever `icons.h` changes.
- A new version of a plugin: raise `version` in its manifest and add its heading to its `CHANGELOG.md`, in its own
  folder; never change its id. A new plugin beside them: a new folder `veille_v<N+1>/` with an id and a component
  name of its own (two plugins of one screen cannot share an ESPHome component).
