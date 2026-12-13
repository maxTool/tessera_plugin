"""design/v7 : la température, l'humidité et la luminosité en jauges, dans un style moderne (anneaux ouverts sur
cartes sombres), en cinq palettes. Waveshare ESP32-S3-Touch-LCD-4B (480x480). Visuel seulement : rien n'engage le code.

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

Ce que le code permet (vérifié) : un anneau est un `lv_arc` (LV_USE_ARC = 1, déjà employé par le plugin air_quality du
dépôt tessera-plugins), à bouts arrondis, d'une seule couleur, le rail et l'arc chacun d'un rôle du thème ; le point
blanc au bout de l'arc est un petit bloc rond (ui::block) posé à l'angle de la valeur ; l'anneau segmenté est une
rangée d'arcs courts. Pas de dégradé sur un arc, pas de canvas (LV_USE_CANVAS = 0) : les couleurs sont donc des rôles
du thème (jamais un nombre), et l'effet « dégradé » des palettes vient du choix d'un rôle par seuil.
"""
import importlib.util
import math
import os
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) == 2:
    sys.argv.append(HERE)
spec = importlib.util.spec_from_file_location('v6', os.path.join(HERE, '..', 'v6', 'maquettes.py'))
v6 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v6)
v1, v2, v5 = v6.v1, v6.v2, v6.v5
Glass, mm, lh, tw, F = v6.Glass, v6.mm, v6.lh, v6.tw, v6.F
W, H, M, GAP, SMALL, ONE, BAR, KEY = v6.W, v6.H, v6.M, v6.GAP, v6.SMALL, v6.ONE, v6.BAR, v6.KEY
INK, MUTED, SUBTLE, CARD, LINE, TRACK = v6.INK, v6.MUTED, v6.SUBTLE, v6.CARD, v6.LINE, v1.TRACK
caps, draw_value, value_width, ascent, split = v6.caps, v6.draw_value, v6.value_width, v6.ascent, v6.split
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE
v1.ICONS.update({'sun-wireless': 0xF17FE})

# ---- Les couleurs : des rôles de theme.h, look sombre (le seul d'un écran de veille) --------------------------------
ROLES = {
    'ACCENT': (0x0A, 0x93, 0xD2), 'MARK_BLUE': (0x00, 0x9F, 0xE3), 'MARK_AMBER': (0xFF, 0xC1, 0x07),
    'MARK_PURPLE': (0x92, 0x6B, 0xC7), 'GOOD': (0x4C, 0xAF, 0x50), 'ALERT': (0xF4, 0x43, 0x36),
    'CHART_3': (0xFF, 0x72, 0x5C), 'CHART_4': (0x6C, 0xC5, 0xB0), 'CHART_5': (0xA4, 0x63, 0xF2),
    'CHART_2': (0xF4, 0xBD, 0x4A), 'ENERGY_SOLAR': (0xFF, 0x98, 0x00), 'ENERGY_BATTERY_IN': (0xF0, 0x62, 0x92),
    'ENERGY_BATTERY_OUT': (0x4D, 0xB6, 0xAC), 'TRACK': TRACK, 'AMBER_TRACK': (0x48, 0x3B, 0x16),
}

# Une jauge : (nom, icône, valeur, fraction de l'étendue, étendue). `lecture` en dessous : la valeur choisie par palette.
GAUGES = [('Température', 'thermometer', '21,5 °C', 0.575, '10 – 30 °C'),
          ('Humidité', 'water-percent', '54 %', 0.54, '0 – 100 %'),
          ('Luminosité', 'sun-wireless', '320 lx', 0.32, '0 – 1000 lx')]

# Une palette : (clé, titre, description, rôles des trois arcs, rôle du rail, couleur de l'heure, jauges propres).
PALETTES = [
    ('semantique', 'A · Sémantique', 'chaud, frais, lumière : un rôle par grandeur',
     ['CHART_3', 'MARK_BLUE', 'MARK_AMBER'], 'TRACK', INK, None),
    ('neon', 'B · Néon', 'rose, cyan, violet : l\'esprit de la capture',
     ['ENERGY_BATTERY_IN', 'ENERGY_BATTERY_OUT', 'CHART_5'], 'TRACK', INK, None),
    ('bleu', 'C · Bleu Tessera', 'un seul rôle, l\'accent de l\'écran : sobre',
     ['ACCENT', 'ACCENT', 'ACCENT'], 'TRACK', INK, None),
    ('seuils', 'D · Seuils', 'vert à l\'aise, ambre à surveiller, rouge hors limite',
     ['MARK_AMBER', 'ALERT', 'GOOD'], 'TRACK', INK,
     [('Température', 'thermometer', '26,8 °C', 0.84, '10 – 30 °C'), ('Humidité', 'water-percent', '78 %', 0.78, '0 – 100 %'),
      ('Luminosité', 'sun-wireless', '320 lx', 0.32, '0 – 1000 lx')]),
    ('ambre', 'E · Ambre (nuit)', 'une famille d\'ambres, le rail brun : doux dans une chambre',
     ['ENERGY_SOLAR', 'MARK_AMBER', 'CHART_2'], 'AMBER_TRACK', ROLES['MARK_AMBER'], None),
]


# ---- Un anneau ouvert ---------------------------------------------------------------------------------------------
S = 4  # le sur-échantillonnage : PIL ne lisse pas ses arcs


def ring(g, cx, cy, d, stroke, frac, colour, track, knob=True, segments=0, ground=CARD):
    """Un anneau de 270° ouvert en bas, de diamètre `d`, l'arc sur `frac` ; `segments` > 0 le coupe en segments."""
    pad = 4
    size = d + 2 * pad
    big = Image.new('RGB', (size * S, size * S), ground)
    dr = ImageDraw.Draw(big)
    c = size * S / 2
    R = d * S / 2
    sw = stroke * S
    rm = R - sw / 2
    start, sweep = 135, 270

    def cap(angle, fill):
        a = math.radians(angle)
        x, y = c + rm * math.cos(a), c + rm * math.sin(a)
        dr.ellipse([x - sw / 2, y - sw / 2, x + sw / 2, y + sw / 2], fill=fill)

    if segments:
        step = sweep / segments
        lit = round(frac * segments)
        gap = 5.0 if segments <= 18 else 3.0
        for i in range(segments):
            a0, a1 = start + i * step + gap / 2, start + (i + 1) * step - gap / 2
            dr.arc([c - R, c - R, c + R, c + R], a0, a1, fill=colour if i < lit else track, width=int(sw))
        end = start + (lit * step if lit else 0)
    else:
        dr.arc([c - R, c - R, c + R, c + R], start, start + sweep, fill=track, width=int(sw))
        cap(start, track)
        cap(start + sweep, track)
        end = start + sweep * frac
        if frac > 0:
            dr.arc([c - R, c - R, c + R, c + R], start, end, fill=colour, width=int(sw))
            cap(start, colour)
            cap(end, colour)
    if knob and frac > 0:
        a = math.radians(end)
        x, y = c + rm * math.cos(a), c + rm * math.sin(a)
        rk = sw * 0.62
        dr.ellipse([x - rk - 2 * S, y - rk - 2 * S, x + rk + 2 * S, y + rk + 2 * S], fill=ground)
        dr.ellipse([x - rk, y - rk, x + rk, y + rk], fill=INK)
    g.im.paste(big.resize((size, size), Image.LANCZOS), (round(cx - size / 2), round(cy - size / 2)))


def gauge_card(g, x, y, w, h, spec, colour, track, segments=0, font=None):
    """Une carte (CARD, rayon SMALL) : l'anneau, le nombre au milieu, l'icône dans l'ouverture, le nom dessous."""
    name, icon, value, frac, _range = spec
    g.block(x, y, w, h, CARD, r=SMALL)
    label_h = lh('BODY') + SMALL
    d = min(w - 2 * SMALL, h - label_h - SMALL)
    stroke = max(8, round(d / 12))
    cx, cy = x + w / 2, y + SMALL + d / 2
    ring(g, cx, cy, d, stroke, frac, colour, track, segments=segments)
    inner = d - 2 * stroke - ONE * 2
    font = font or ('VALUE' if value_width(value, 'VALUE') <= inner * 0.92 else 'HEADLINE')
    base = cy + ascent(font) * 0.40 - ONE
    draw_value(g, cx - inner / 2, base, value, font, INK, w=inner, align='center')
    s = lh('ICON_SMALL')
    g.icon(round(cx), round(cy + d * 0.5 - stroke - s * 0.28), icon, 'ICON_SMALL', colour)
    caps(g, x, y + h - SMALL - lh('BODY') + ascent('BODY') - 1, name, 'BODY', MUTED, w=w, align='center')


# ---- L'en-tête (celui de v6, avec la couleur de l'heure au choix) ---------------------------------------------------
def header(g, music, clock):
    aw = W - 2 * M
    if music:
        w, h = v2.flip(Glass(), 0, 0, 'DIGITS', ONE, SMALL, clock, dot=False)
        x = (W - w) // 2
        v5.flip_time(g, x, M, 'DIGITS', ONE, SMALL, clock)
        top = M + (h - lh('ICON') - lh('HEADLINE')) // 2
        g.icon(M + lh('ICON') // 2, top + lh('ICON') // 2, 'weather-cloudy', 'ICON', INK)
        v6.draw_value(g, M, top + lh('ICON') + ascent('HEADLINE'), '-0,1 °C', 'HEADLINE', INK)
        rx, rw = x + w + GAP, M + aw - x - w - GAP
        top = M + (h - lh('BODY') - lh('BODY_LARGE') - ONE) // 2
        caps(g, rx, top + ascent('BODY'), 'Lundi', 'BODY', SUBTLE, w=rw, align='right')
        g.label(rx, top + lh('BODY') + ONE, '7 décembre', 'BODY_LARGE', INK, w=rw, align='right')
        return M + h + ONE
    w, h = v2.flip(Glass(), 0, 0, 'DIGITS_LARGE', SMALL, GAP, clock, dot=False)
    v5.flip_time(g, (W - w) // 2, M, 'DIGITS_LARGE', SMALL, GAP, clock)
    y = M + h + ONE
    line = max(lh('ICON'), lh('HEADLINE'))
    base = y + (line - lh('HEADLINE')) // 2 + ascent('HEADLINE')
    g.icon(M + ONE + lh('ICON') // 2, y + line // 2, 'weather-cloudy', 'ICON', INK)
    x = M + ONE + lh('ICON') + ONE
    x += v6.draw_value(g, x, base, '-0,1 °C', 'HEADLINE', INK) + SMALL
    caps(g, x, base, 'Nuageux', 'BODY', SUBTLE)
    date_w = tw('7 décembre', 'BODY_LARGE')
    g.d.text((M + W - 2 * M - ONE - date_w, base), '7 décembre', font=F['BODY_LARGE'], fill=INK, anchor='ls')
    caps(g, M, base, 'Lundi', 'BODY', SUBTLE, w=W - 2 * M - ONE - date_w - SMALL, align='right')
    return y + line + SMALL


def page(palette, music, segments=0):
    key, title, sub, roles, track, clock, own = palette
    g = Glass()
    y = header(g, music, clock)
    bottom = v6.band(g) - ONE if music else H - M
    avail = bottom - y
    gap = ONE if music else SMALL
    cw = (W - 2 * M - 2 * gap) // 3
    ch = min(avail, cw + lh('BODY') + SMALL)
    top = y + (avail - ch) // 2
    # Les trois nombres dans la même police : la plus grande où le plus long tient dans l'anneau.
    specs = own or GAUGES
    d = min(cw - 2 * SMALL, ch - lh('BODY') - 2 * SMALL)
    inner = d - 2 * max(8, round(d / 12)) - 2 * ONE
    font = 'VALUE' if all(value_width(sp[2], 'VALUE') <= inner * 0.92 for sp in specs) else 'HEADLINE'
    for i, spec in enumerate(specs):
        gauge_card(g, M + i * (cw + gap), top, cw, ch, spec, ROLES[roles[i]], ROLES[track], segments, font)
    return g


def main():
    os.makedirs(OUT, exist_ok=True)
    rest, play = [], []
    for p in PALETTES:
        for music, bucket in ((False, rest), (True, play)):
            g = page(p, music)
            g.save('page_%s_%s' % (p[0], 'lecture' if music else 'sans_musique'))
            bucket.append((g.im, p[1], p[2]))
    v1.planche(rest, 'planche_v7_palettes', 3, 0.75)
    v1.planche(play, 'planche_v7_lecture', 3, 0.75)
    styles = []
    for seg, title, sub in ((0, 'Anneau continu', 'un arc à bouts arrondis et son point'),
                            (18, 'Anneau segmenté', '18 arcs courts par jauge : une soixantaine d\'objets')):
        for music in (False, True):
            g = page(PALETTES[0], music, segments=seg)
            g.save('page_styles_%s_%s' % ('segmente' if seg else 'continu', 'lecture' if music else 'sans_musique'))
            styles.append((g.im, title + (' · en lecture' if music else ' · sans musique'), sub))
    v1.planche(styles, 'planche_v7_styles', 2, 0.9)


if __name__ == '__main__':
    main()
