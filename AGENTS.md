# veille: plugins for Tessera, one folder per version

This repository holds the screensaver plugin `veille` for Tessera, the ESP32 touch screens for Home Assistant. Each
folder `veille_v<N>/` is one complete version of the plugin (same id `veille` in every folder). Its rules, its docs and
its tools live in the plugins repository: clone it beside this one, then read its AGENTS.md before you change
anything.

```sh
git clone https://github.com/MaxGramser/tessera-plugins ../tessera-plugins
```

- The rules and the order to read the docs in: `../tessera-plugins/AGENTS.md`.
- Check a version, after every change: `python3 ../tessera-plugins/tools/check.py veille_v1` (must print
  `veille_v1: ok`).
- Unit tests of the logic without LVGL: `veille_v1/tests/test_logic.cpp` (command in its first lines).
- See what it draws on every kind of screen: `python3 ../tessera-plugins/tools/preview.py veille_v1 --strict`
  (`--setup` once first; `../tessera-plugins/docs/PREVIEW.md`), then `tools/store_image.py veille_v1` for `store.png`.
- The Home Assistant side (the sensor the panel reads) is in `veille_v1/homeassistant/`: keep its attribute names
  (`labels`, `values`, `icons`, `tones`) in step with the manifest and `PanelSaver::on_state`, and every icon name it
  sends in `components/veille/icons.h`.
- A new version: copy the last folder to `veille_v<N+1>/`, raise `version` in its manifest and add its heading to its
  `CHANGELOG.md`; never change the id.
