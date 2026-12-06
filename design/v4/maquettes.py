"""design/v4 : la piste B de la v3 (bandeau météo pleine largeur, avec l'humidité et le vent), l'heure toujours au
centre, le jour et la date à droite, et des icônes d'entités choisies par la personne. Waveshare
ESP32-S3-Touch-LCD-4B (480x480), marge ui::mm(1).

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

Reprend ../v3/maquettes.py (et par lui ../v1 et ../v2).
"""
import importlib.util
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) == 2:
    sys.argv.append(HERE)
spec = importlib.util.spec_from_file_location('v3', os.path.join(HERE, '..', 'v3', 'maquettes.py'))
v3 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v3)
v1, v2 = v3.v1, v3.v2
from_v3 = ('Glass', 'mm', 'lh', 'tw', 'tiles', 'band', 'weather_strip', 'annotate', 'planche', 'ICONS', 'INK', 'MUTED',
           'AMBER', 'W', 'H', 'M', 'GAP', 'SMALL', 'ONE')
globals().update({k: getattr(v3, k) for k in from_v3})
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE

# Deux icônes choisies par la personne (« mdi:sofa Salon », « mdi:ceiling-light »), du jeu de Tessera.
ICONS.update({'sofa': 0xF04B9, 'ceiling-light': 0xF0769, 'door-closed': 0xF081B})
ENT = [('Salon', '21,5 °C', 'sofa', ''), ('Lampe salon', 'Allumée', 'ceiling-light', 'on'),
       ('Chambre', '19 °C', 'thermometer', ''), ('Cuisine', 'Éteinte', 'lightbulb', ''),
       ('Extérieur', '8,2 °C', 'thermometer', ''), ("Porte d'entrée", 'Fermée', 'door-closed', '')]


def day_date(g, x, y, w, h):
    """Le jour (BODY_LARGE INK) sur la date (BODY_LARGE MUTED), alignés à droite, au milieu de la hauteur `h`."""
    top = y + (h - 2 * lh('BODY_LARGE')) // 2
    g.label(x, top, v1.WEEKDAY, 'BODY_LARGE', INK, w=w, align='right', name='jour')
    g.label(x, top + lh('BODY_LARGE'), v1.DAY, 'BODY_LARGE', MUTED, w=w, align='right', name='date')


def page(n, music):
    g = Glass()
    aw = W - 2 * M
    if music:
        # L'heure au centre en DIGITS ; le jour et la date dans la place à sa droite.
        w, h = v2.flip(Glass(), 0, 0, 'DIGITS', ONE, SMALL, AMBER, dot=False)
        x = (W - w) // 2
        v2.flip(g, x, M, 'DIGITS', ONE, SMALL, AMBER)
        day_date(g, x + w + GAP, M, M + aw - x - w - GAP, h)
        y = M + h + ONE
        y += weather_strip(g, y) + ONE
        by = band(g, 'playing')
        tiles(g, ENT[:n], M, y, aw, by - ONE - y, ONE)
        return g
    # Sans musique : l'heure en DIGITS_LARGE au centre ; dessous, le jour et la date à droite ; puis la météo.
    w, h = v2.flip(Glass(), 0, 0, 'DIGITS_LARGE', SMALL, GAP, AMBER, dot=False)
    v2.flip(g, (W - w) // 2, M, 'DIGITS_LARGE', SMALL, GAP, AMBER)
    y = M + h + ONE
    g.label(M, y, v1.DATE, 'BODY_LARGE', MUTED, w=aw - ONE, align='right', name='jour et date')
    y += lh('BODY_LARGE') + ONE
    y += weather_strip(g, y) + SMALL
    tiles(g, ENT[:n], M, y, aw, H - M - y, SMALL)
    return g


def main():
    os.makedirs(OUT, exist_ok=True)
    cells, md = [], ['# Grilles cotées v4 (480x480, Waveshare 4B, marge 7 px)', '',
                     'Généré par `maquettes.py`. Mêmes conventions que `../v1/cotes.md`.', '']
    for music in (True, False):
        for n in (2, 4, 6):
            g = page(n, music)
            st = 'lecture' if music else 'sans_musique'
            g.save('page_%s_%d' % (st, n))
            cells.append((g.im, '%d entités · %s' % (n, 'en lecture' if music else 'sans musique'),
                          'heure au centre, jour et date à droite, bandeau météo'))
            if n == 6:
                md += ['## %s · 6 entités' % ('En lecture' if music else 'Sans musique'), '',
                       '| Zone | x | y | w | h | Détail |', '|---|---:|---:|---:|---:|---|']
                md += ['| %s%s | %d | %d | %d | %d | %s |' % (z, ' (tactile)' if t else '', x, y, w, h, d)
                       for z, x, y, w, h, d, t in g.zones]
                md.append('')
    planche(cells, 'planche_v4', 3)
    with open(os.path.join(OUT, 'cotes.md'), 'w') as f:
        f.write('\n'.join(md) + '\n')


if __name__ == '__main__':
    main()
