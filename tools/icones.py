#!/usr/bin/env python3
"""Les planches d'icônes de docs/ICONES.md : chaque icône du jeu de Tessera (veille_v2/components/glance_screensaver/icons.h),
dessinée avec son nom, une planche SVG par famille dans docs/icones/, et la page docs/ICONES.md qui les montre.

Les dessins viennent du paquet npm @mdi/svg (Material Design Icons, licence Apache 2.0), à télécharger à part :

    npm pack @mdi/svg@7.4.47 && tar xzf mdi-svg-7.4.47.tgz
    python3 tools/icones.py package/svg

À refaire quand icons.h change (le jeu de Tessera grandit)."""
import html
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
ICONS_H = ROOT / 'veille_v2' / 'components' / 'glance_screensaver' / 'icons.h'
OUT = ROOT / 'docs' / 'icones'
PAGE = ROOT / 'docs' / 'ICONES.md'

# Les familles, dans l'ordre de la page : la première dont le motif reconnaît le nom l'emporte.
FAMILIES = [
    ('climat', 'Climat et air', r'^(thermo|thermostat|air-|heat|radiator|fan|ceiling-fan|snowflake|sun-snowflake|fire|'
     r'fireplace|molecule|water-percent|water-opacity|arrow-oscillating|angle-acute|current-ac)'),
    ('meteo', 'Météo et ciel', r'^(weather|sun-wireless|brightness|compass-rose)'),
    ('energie', 'Énergie', r'^(flash|lightning|solar|transmission|battery|car-battery|power|meter|ev-station|'
     r'home-battery|leaf|sine-wave|gauge|speedometer)'),
    ('lumieres', 'Lumières', r'^(lightbulb|lamp|floor-lamp|desk-lamp|ceiling-light|chandelier|led-|light-|outdoor-lamp|'
     r'wall-sconce|spotlight|alarm-light)'),
    ('ouvertures', 'Ouvertures et volets', r'^(door|window|garage|gate|blinds|curtains|roller-shade|awning)'),
    ('securite', 'Sécurité et alertes', r'^(lock|shield|security|smoke|cctv|alert|alarm|bell|doorbell|motion|'
     r'water-alert|radioactive|octagon|eye)'),
    ('media', 'Média et son', r'^(music|spotify|speaker|play|pause|stop|skip|volume|television|cast|radio|record|album|'
     r'headphones|podcast|soundbar|projector|remote|audio|movie|repeat|shuffle|guitar|piano|microphone|account-music|'
     r'playlist|ear-)'),
    ('maison', 'Électroménager et maison', r'^(washing|tumble|dishwasher|fridge|microwave|stove|kettle|coffee|toaster|'
     r'grill|oven|robot|broom|vacuum|bathtub|shower|toilet|bed|sofa|desk|home|water|pool|sprinkler|storage|pipe|trash|'
     r'recycle|chef|silverware|spoon|mailbox|package|printer|laptop|monitor|phone|router|wifi|lan|bluetooth|database|'
     r'weight|diabetes|ph$)'),
    ('personnes', 'Personnes et lieux', r'^(account|run|bike|car|bus|train|airplane|map|baby|cat|dog|tree|flower|grass|'
     r'sprout|briefcase|cake|gift|party|heart|star|cash|finance|calendar|clock|timer|progress-clock|sleep|power-sleep)'),
]
OTHER = ('divers', 'Interface et divers')

COLS, CELL_W, CELL_H, ICON = 6, 150, 92, 36


def family_of(name):
    for key, title, pattern in FAMILIES:
        if re.search(pattern, name):
            return key, title
    return OTHER


def sheet(names, paths):
    """Une planche : des cartes claires (lisibles sur le fond clair comme sombre de GitHub), l'icône et son nom."""
    rows = (len(names) + COLS - 1) // COLS
    w, h = COLS * CELL_W, rows * CELL_H
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}" '
           f'font-family="Roboto Mono, Menlo, Consolas, monospace">']
    for i, name in enumerate(names):
        x, y = (i % COLS) * CELL_W, (i // COLS) * CELL_H
        out.append(f'<rect x="{x + 4}" y="{y + 4}" width="{CELL_W - 8}" height="{CELL_H - 8}" rx="12" '
                   f'fill="#ffffff" stroke="#d9dde3"/>')
        s = ICON / 24
        out.append(f'<path transform="translate({x + (CELL_W - ICON) / 2} {y + 14}) scale({s})" fill="#1b1d21" '
                   f'd="{paths[name]}"/>')
        size = 12 if len(name) <= 18 else 10
        out.append(f'<text x="{x + CELL_W / 2}" y="{y + CELL_H - 18}" font-size="{size}" text-anchor="middle" '
                   f'fill="#4a5059">{html.escape(name)}</text>')
    out.append('</svg>')
    return '\n'.join(out) + '\n'


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    svg_dir = pathlib.Path(sys.argv[1])
    names = sorted(set(re.findall(r'\{"([a-z0-9-]+)", 0x', ICONS_H.read_text())))
    paths = {}
    for name in names:
        found = re.search(r' d="([^"]+)"', (svg_dir / f'{name}.svg').read_text())
        paths[name] = found.group(1)
    groups = {}
    for name in names:
        groups.setdefault(family_of(name), []).append(name)
    order = [(k, t) for k, t, _ in FAMILIES] + [OTHER]
    OUT.mkdir(parents=True, exist_ok=True)
    for old in OUT.glob('*.svg'):
        old.unlink()
    lines = [
        '# Icônes de l\'écran',
        '',
        f'Les {len(names)} icônes que l\'écran Tessera sait afficher, celles du jeu de Tessera '
        '([icons.h](../veille_v2/components/glance_screensaver/icons.h)). Elles servent dans la liste **Tuiles, dans l\'ordre** '
        '(groupe Noms, icônes et couleurs) de Glance Screensaver et Glance Minimal, après le `=` de la ligne d\'une '
        'tuile :',
        '',
        '```text',
        'Salon = mdi:sofa Séjour',
        'Extérieur = mdi:thermometer',
        'Lampe = mdi:ceiling-light #ambre/bleu',
        '```',
        '',
        'Le préfixe `mdi:` est nécessaire dans ce champ. Un nom absent de cette liste garde l\'icône de l\'entité dans '
        'Home Assistant. Le mode d\'emploi complet, couleurs comprises : '
        '[Icônes et couleurs](../veille_v2/README.fr.md#icônes-et-couleurs).',
        '',
        '**Familles** : ' + ' · '.join(f'[{t}](#{k})' for k, t in order if (k, t) in groups),
        '',
    ]
    for key, title in order:
        group = groups.get((key, title))
        if not group:
            continue
        (OUT / f'{key}.svg').write_text(sheet(group, paths))
        lines += [f'<a id="{key}"></a>', '', f'## {title} ({len(group)})', '',
                  f'![{title}](icones/{key}.svg)', '',
                  '<details><summary>Les noms, à copier</summary>', '', '```text',
                  *(f'mdi:{n}' for n in group), '```', '', '</details>', '']
    lines += ['---', '',
              'Dessins : [Material Design Icons](https://pictogrammers.com/library/mdi/) (licence Apache 2.0), '
              'qui peuvent différer légèrement du rendu de l\'écran. Planches générées par '
              '[tools/icones.py](../tools/icones.py) ; à refaire quand `icons.h` change.', '']
    PAGE.write_text('\n'.join(lines))
    print(f'{len(names)} icônes, {len(groups)} familles : {PAGE.relative_to(ROOT)}, {OUT.relative_to(ROOT)}/')


if __name__ == '__main__':
    main()
