"""design/v2 : la piste A « Bandeau » de la v1, avec l'heure en cartes à rabat (le style du plugin flip_clock de
Tessera) et une couleur d'heure au choix. Waveshare ESP32-S3-Touch-LCD-4B (480x480) seulement.

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

Reprend les primitives et les données de ../v1/maquettes.py (mêmes polices, rôles, marges, entités, morceau).
"""
import importlib.util
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) == 2:
    sys.argv.append(HERE)  # les images de v1 (Glass.save, planche) s'écrivent ici
spec = importlib.util.spec_from_file_location('v1', os.path.join(HERE, '..', 'v1', 'maquettes.py'))
v1 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v1)
v1.use('4b')
from_v1 = ('Glass', 'mm', 'lh', 'tw', 'grid', 'badge', 'progress', 'keys', 'annotate', 'planche', 'ENT', 'SONG',
           'STATES', 'STATE_TITLE', 'CARD', 'INK', 'MUTED', 'PAGE', 'ACCENT', 'ALERT', 'GOOD', 'ROLE')
globals().update({k: getattr(v1, k) for k in from_v1})
W, H, M, GAP, SMALL, KEY = v1.W, v1.H, v1.M, v1.GAP, v1.SMALL, v1.KEY
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE

# Les couleurs que l'option « Couleur de l'heure » propose : des rôles du thème, jamais une couleur en dur.
# (valeur de l'option, libellé, rôle ou ton, couleur sombre du rôle dans theme.h)
COLOURS = [
    ('amber', 'Ambre', 'theme::MARK_AMBER', (0xFF, 0xC1, 0x07)),
    ('white', 'Blanc', 'theme::INK', (0xDA, 0xDA, 0xDA)),
    ('blue', 'Bleu', 'theme::ACCENT', (0x0A, 0x93, 0xD2)),
    ('green', 'Vert', 'theme::MARK_GREEN', (0x4C, 0xAF, 0x50)),
    ('purple', 'Violet', 'theme::MARK_PURPLE', (0x92, 0x6B, 0xC7)),
    ('red', 'Rouge (nuit)', 'Tone::ALERT', (0xF4, 0x43, 0x36)),
]
for _, _, role, rgb in COLOURS:
    ROLE.setdefault(rgb, role.split('::')[1])
TIME_H, TIME_M = v1.TIME.split(':')


def flip(g, x, y, font, pad, gap, colour, dot=True):
    """Deux cartes CARD (heures, minutes), les chiffres centrés dans `colour`, une charnière noire (PAGE) en travers,
    un point entre les cartes (allumé les secondes paires). Rend la largeur et la hauteur du tout."""
    cw = int(tw('88', font)) + 2 * pad
    ch = lh(font) + 2 * pad
    hinge = max(2, mm(0.3))
    for i, text in enumerate((TIME_H, TIME_M)):
        cx = x + i * (cw + gap)
        g.block(cx, y, cw, ch, CARD, r=mm(2))
        g.label(cx, y + pad, text, font, colour, w=cw, align='center')
        g.block(cx, y + pad + (lh(font) - hinge) // 2, cw, hinge, PAGE)
        g.zone('carte ' + ('heures' if i == 0 else 'minutes'), cx, y, cw, ch,
               'bloc CARD rayon %d ; %s %s centré à %d px du haut ; charnière PAGE %d px' % (
                   mm(2), font, ROLE[colour], pad, hinge))
    if dot:
        d = mm(1.5)
        dx, dy = x + cw + (gap - d) // 2, y + (ch - d) // 2
        g.d.ellipse([dx, dy, dx + d - 1, dy + d - 1], fill=colour)
        g.zone('point des secondes', dx, dy, d, d, 'rond %s, allumé les secondes paires' % ROLE[colour])
    return 2 * cw + gap, ch


def page(state, colour):
    g = Glass()
    aw = W - 2 * M
    if state is None:
        # Sans musique : les cartes en DIGITS_LARGE au centre, la date dessous, les entités en grandes cellules.
        pad, gap = SMALL, GAP
        w, h = flip(g, 0, 0, 'DIGITS_LARGE', pad, gap, colour, dot=False)  # mesure, redessinée ci-dessous
        g = Glass()
        flip(g, (W - w) // 2, M, 'DIGITS_LARGE', pad, gap, colour)
        y = M + h + SMALL
        g.label(M, y, v1.DATE, 'BODY_LARGE', MUTED, w=aw, align='center', name='date')
        y += lh('BODY_LARGE') + SMALL
        grid(g, ENT, M, y, aw, H - M - y, 3)
        return g
    # Avec musique : les cartes en DIGITS en haut à gauche, le jour et la date à droite.
    w, h = flip(g, M, M, 'DIGITS', mm(1), SMALL, colour)
    two = 2 * lh('BODY_LARGE')
    top = M + (h - two) // 2
    g.label(M, top, v1.WEEKDAY, 'BODY_LARGE', INK, w=aw, align='right', name='jour')
    g.label(M, top + lh('BODY_LARGE'), v1.DAY, 'BODY_LARGE', MUTED, w=aw, align='right', name='date')
    y = M + h + mm(1.5)
    pad, cover = SMALL, mm(10)
    band_h = pad + cover + SMALL + lh('BODY') + SMALL + KEY + pad
    by = H - M - band_h
    grid(g, ENT, M, y, aw, by - mm(1.5) - y, 3, gap=mm(1.5))
    g.block(M, by, aw, band_h, CARD, r=GAP, name='bandeau')
    g.cover(M + pad, by + pad, cover, mm(1.5))
    tx, tw_ = M + pad + cover + SMALL, aw - 2 * pad - cover - SMALL
    badge(g, tx, by + pad - mm(0.5), tw_, state)
    g.label(tx, by + pad + lh('BODY') - mm(0.5), SONG['title'] + ' · ' + SONG['artist'], 'TITLE', INK, w=tw_,
            name='titre · artiste')
    py = by + pad + cover + SMALL
    progress(g, M + pad, py, aw - 2 * pad, SONG, times='sides')
    keys(g, M + pad, py + lh('BODY') + SMALL, aw - 2 * pad, KEY, state, volume=True)
    return g


def main():
    os.makedirs(OUT, exist_ok=True)
    amber = COLOURS[0][3]
    cells = []
    md = ['# Grilles cotées v2 : piste A · Bandeau, heure en cartes (480x480, Waveshare 4B)', '',
          'Généré par `maquettes.py`. Mêmes conventions que `../v1/cotes.md` ; seules changent les zones de l\'heure et '
          'ce qui en dépend. Couleur des chiffres et du point : l\'option `clock_colour` (ici Ambre).', '']
    for st, state in STATES:
        g = page(state, amber).save('page_flip_%s' % st)
        cells.append((g.im, 'A · Bandeau, heure en cartes · %s' % STATE_TITLE[st], 'Waveshare 4B, 480x480, ambre'))
        md += ['## %s' % STATE_TITLE[st], '', '| Zone | x | y | w | h | Détail |', '|---|---:|---:|---:|---:|---|']
        md += ['| %s%s | %d | %d | %d | %d | %s |' % (n, ' (tactile)' if t else '', x, y, w, h, d)
               for n, x, y, w, h, d, t in g.zones]
        md.append('')
        if state is None:
            cotes = annotate(g, 'Heure en cartes, sans musique')
        if state == 'playing':
            cotes_play = annotate(g, 'Heure en cartes, en lecture')
    planche(cells, 'planche_flip', 3)
    planche([(cotes_play, 'Grille cotée (x2) · en lecture', 'magenta : zones ; cyan : touches'),
             (cotes, 'Grille cotée (x2) · sans musique', 'magenta : zones')], 'cotes_flip', 2)
    # Le nuancier : le haut de la page sans musique dans chaque couleur de l'option.
    crops = []
    for value, label, role, rgb in COLOURS:
        im = page(None, rgb).im.crop((0, 0, W, M + 240))
        crops.append((im, label, '%s (option `%s`)' % (role, value)))
    planche(crops, 'nuancier_heure', 3)
    with open(os.path.join(OUT, 'cotes.md'), 'w') as f:
        f.write('\n'.join(md) + '\n')


if __name__ == '__main__':
    main()
