"""design/v6 : la typographie des deux plugins, sur les vraies données de l'écran (Waveshare 4B, 480x480).

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

Les polices restent celles de l'écran (Roboto, tailles fixes : DIGITS 64, VALUE 38, HEADLINE 27, TITLE 18 gras,
BODY_LARGE 21, BODY 16). Ce qui change, points retenus 1 à 5 :
  1. les valeurs : le nombre dans la plus grande police qui tient, l'unité en petit (BODY, gris) sur la même ligne de base ;
  2. la hiérarchie : valeur en INK, nom en MUTED, petites étiquettes en SUBTLE ;
  3. les étiquettes en petites capitales espacées (noms des entités, jour, « SPOTIFY ») ;
  4. les lignes de base alignées (nom et valeur d'une ligne, nombre et unité) ;
  5. les textes longs sur deux lignes (titre du morceau, noms des tuiles) plutôt que coupés.
"""
import importlib.util
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) == 2:
    sys.argv.append(HERE)
spec = importlib.util.spec_from_file_location('v5', os.path.join(HERE, '..', 'v5', 'maquettes.py'))
v5 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v5)
v1, v2 = v5.v1, v5.v2
Glass, mm, lh, tw, F = v1.Glass, v1.mm, v1.lh, v1.tw, v1.F
W, H, M, GAP, SMALL, KEY, BAR, ONE = v5.W, v5.H, v5.M, v5.GAP, v5.SMALL, v5.KEY, v5.BAR, v5.ONE
INK, MUTED, LINE, CARD = v1.INK, v1.MUTED, v1.LINE, v1.CARD
SUBTLE = v1.SUBTLE
AMBER = v5.HUE['amber']
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE
TRACKING = 1.0  # l'espacement des petites capitales, en px


# ---- Les primitives typographiques --------------------------------------------------------------------------------
def ascent(font):
    return F[font].getmetrics()[0]


def caps(g, x, baseline, text, font, colour, w=None, align='left', tracking=TRACKING):
    """Des petites capitales espacées, posées sur `baseline`. Rend leur largeur."""
    text = text.upper()
    f = F[font]
    width = sum(f.getlength(c) for c in text) + tracking * max(0, len(text) - 1)
    if w is not None and width > w:  # trop long : coupé de points
        while text and sum(f.getlength(c) for c in text + '…') + tracking * len(text) > w:
            text = text[:-1]
        text = text.rstrip() + '…'
        width = sum(f.getlength(c) for c in text) + tracking * max(0, len(text) - 1)
    cx = x + (w - width if align == 'right' and w is not None else ((w - width) / 2 if align == 'center' and w else 0))
    for c in text:
        g.d.text((cx, baseline), c, font=f, fill=colour, anchor='ls')
        cx += f.getlength(c) + tracking
    return width


NUMBER = re.compile(r'^(-?\d+(?:[.,]\d+)?)(?![\d:])\s*([^\d:]*)$')  # une heure (« 16:00 ») reste entière


def split(value):
    """« 20,5 °C » -> (« 20,5 », « °C ») ; une valeur qui n'est pas un nombre reste entière."""
    m = NUMBER.match(value)
    return (m.group(1), m.group(2)) if m else (value, '')


def value_width(value, font):
    num, unit = split(value)
    return tw(num, font) + ((ONE // 2 + tw(unit, 'BODY')) if unit else 0)


def draw_value(g, x, baseline, value, font, colour, w=None, align='left'):
    """Le nombre dans `font` et l'unité en BODY gris, sur la même ligne de base."""
    num, unit = split(value)
    width = value_width(value, font)
    if w is not None and align == 'right':
        x = x + w - width
    elif w is not None and align == 'center':
        x = x + (w - width) / 2
    g.d.text((x, baseline), num, font=F[font], fill=colour, anchor='ls')
    if unit:
        g.d.text((x + tw(num, font) + ONE // 2, baseline), unit, font=F['BODY'], fill=MUTED, anchor='ls')
    return width


def fit_value(value, room, height, fonts=('DIGITS', 'VALUE', 'HEADLINE', 'TITLE')):
    """La plus grande police où le nombre (et son unité) tient en largeur et en hauteur. DIGITS ne sert qu'aux nombres."""
    num, unit = split(value)
    for f in fonts:
        if f == 'DIGITS' and not NUMBER.match(value):
            continue
        if value_width(value, f) <= room and lh(f) <= height:
            return f
    return fonts[-1]


def wrap(text, font, w, lines=2):
    words, rows, cur = text.split(), [], ''
    for word in words:
        t = (cur + ' ' + word).strip()
        if tw(t, font) <= w or not cur:
            cur = t
        else:
            rows.append(cur)
            cur = word
    rows.append(cur)
    if len(rows) > lines:
        rows = rows[:lines - 1] + [' '.join(rows[lines - 1:])]
    return rows


# ---- Les données des photos ---------------------------------------------------------------------------------------
TIME = v5.TIME
ENT = [('thermometer', '20,5 °C', 'Salon'), ('water-percent', '38,4 %', 'Humidité'),
       ('sun-wireless', '23,2 lx', 'Luminosité'), ('package-up', 'À jour', 'Core'),
       ('calendar', '16:00', 'Kiné · Dr Martin')]
SONG = v5.SONG


# ---- L'en-tête, commun aux deux plugins ---------------------------------------------------------------------------
def header(g, music):
    aw = W - 2 * M
    if music:
        w, h = v2.flip(Glass(), 0, 0, 'DIGITS', ONE, SMALL, INK, dot=False)
        x = (W - w) // 2
        v5.flip_time(g, x, M, 'DIGITS', ONE, SMALL, INK)
        # À gauche la météo : l'icône sur la température (nombre en HEADLINE, « °C » petit).
        top = M + (h - lh('ICON') - lh('HEADLINE')) // 2
        g.icon(M + lh('ICON') // 2, top + lh('ICON') // 2, 'weather-cloudy', 'ICON', INK)
        draw_value(g, M, top + lh('ICON') + ascent('HEADLINE'), '-0,1 °C', 'HEADLINE', INK)
        # À droite : LUNDI en petites capitales, la date dessous, alignés à droite.
        rx, rw = x + w + GAP, M + aw - x - w - GAP
        top = M + (h - lh('BODY') - lh('BODY_LARGE') - ONE) // 2
        caps(g, rx, top + ascent('BODY'), 'Lundi', 'BODY', SUBTLE, w=rw, align='right')
        g.label(rx, top + lh('BODY') + ONE, '7 décembre', 'BODY_LARGE', INK, w=rw, align='right')
        return M + h + ONE
    w, h = v2.flip(Glass(), 0, 0, 'DIGITS_LARGE', SMALL, GAP, INK, dot=False)
    v5.flip_time(g, (W - w) // 2, M, 'DIGITS_LARGE', SMALL, GAP, INK)
    y = M + h + ONE
    line = max(lh('ICON'), lh('HEADLINE'))
    base = y + (line - lh('HEADLINE')) // 2 + ascent('HEADLINE')
    g.icon(M + ONE + lh('ICON') // 2, y + line // 2, 'weather-cloudy', 'ICON', INK)
    x = M + ONE + lh('ICON') + ONE
    x += draw_value(g, x, base, '-0,1 °C', 'HEADLINE', INK) + SMALL
    caps(g, x, base, 'Nuageux', 'BODY', SUBTLE)
    # Le jour en petites capitales et la date, sur la même ligne de base que la température.
    date_w = tw('7 décembre', 'BODY_LARGE')
    g.d.text((M + W - 2 * M - ONE - date_w, base), '7 décembre', font=F['BODY_LARGE'], fill=INK, anchor='ls')
    caps(g, M, base, 'Lundi', 'BODY', SUBTLE, w=W - 2 * M - ONE - date_w - SMALL, align='right')
    return y + line + SMALL


# ---- Le bandeau musique compact (les deux plugins) ----------------------------------------------------------------
def band(g):
    aw = W - 2 * M
    pad, cover = SMALL, mm(10)
    band_h = pad + cover + ONE + BAR + SMALL + KEY + pad
    by = H - M - band_h
    g.block(M, by, aw, band_h, CARD, r=GAP)
    g.cover(M + pad, by + pad, cover, mm(1.5))
    tx, tw_ = M + pad + cover + SMALL, aw - 2 * pad - cover - SMALL
    s = lh('ICON_SMALL')
    base = by + pad + ascent('BODY')
    g.icon(tx + s // 2, by + pad + lh('BODY') // 2, 'spotify', 'ICON_SMALL', v1.GOOD)
    times = '%s / %s' % (v5.hms(SONG['pos']), v5.hms(SONG['dur']))
    times_w = tw(times, 'BODY')
    g.d.text((tx + tw_ - times_w, base), times, font=F['BODY'], fill=MUTED, anchor='ls')
    # « SPOTIFY · PLUTÔT CAUSTIQUE » en petites capitales ; le titre sur deux lignes en dessous.
    caps(g, tx + s + ONE, base, 'Spotify · ' + SONG['artist'], 'BODY', SUBTLE, w=tw_ - s - ONE - times_w - SMALL)
    y = by + pad + lh('BODY')
    for row in wrap(SONG['title'], 'TITLE', tw_):
        g.label(tx, y, row, 'TITLE', INK, w=tw_)
        y += lh('TITLE')
    py = by + pad + cover + ONE
    g.block(M + pad, py, aw - 2 * pad, BAR, v1.TRACK, r=BAR // 2)
    g.block(M + pad, py, round((aw - 2 * pad) * SONG['pos'] / SONG['dur']), BAR, v1.ACCENT, r=BAR // 2)
    v1.keys(g, M + pad, py + BAR + SMALL, aw - 2 * pad, KEY, 'playing', volume=False, gap=GAP)
    return by


# ---- Glance Minimal : la liste ------------------------------------------------------------------------------------
def minimal_list(g, x, y, w, h):
    n = len(ENT)
    rh = min(h // n, max(lh('HEADLINE'), lh('BODY_LARGE')) + 4 * ONE)
    s = lh('ICON_SMALL')
    # Une seule police de nombres pour toute la liste : la plus grande qui tient dans chaque ligne.
    fonts = [fit_value(e[1], w // 2, rh - 2, ('VALUE', 'HEADLINE', 'TITLE')) for e in ENT]
    font = max(fonts, key=['VALUE', 'HEADLINE', 'TITLE'].index)
    for i, (icon, value, name) in enumerate(ENT):
        yy = y + i * rh
        if i:
            g.block(x + s + SMALL, yy, w - s - SMALL, 1, LINE)
        base = yy + (rh - lh(font)) // 2 + ascent(font)
        g.icon(x + s // 2, yy + rh // 2, icon, 'ICON_SMALL', AMBER if icon == 'calendar' else MUTED)
        vw = value_width(value, font)
        caps(g, x + s + SMALL, base, name, 'BODY', MUTED, w=w - s - SMALL - vw - GAP)
        draw_value(g, x, base, value, font, AMBER if icon == 'calendar' else INK, w=w, align='right')


def minimal(music):
    g = Glass()
    y = header(g, music)
    bottom = band(g) - ONE if music else H - M
    minimal_list(g, M + ONE, y, W - 2 * M - 2 * ONE, bottom - y)
    return g


# ---- Glance Screensaver : les tuiles ------------------------------------------------------------------------------
def screensaver_tiles(g, x, y, w, h, gap):
    counts = v5.rows_for(len(ENT), w, h, gap)
    ch = (h - (len(counts) - 1) * gap) // len(counts)
    i = 0
    for r, k in enumerate(counts):
        cw = (w - (k - 1) * gap) // k
        cells = [(x + c * (cw + gap), y + r * (ch + gap), cw, ch) for c in range(k)]
        items = ENT[i:i + k]
        i += k
        # Le nom en petites capitales, sur une ou deux lignes ; le nombre au plus grand qui tient, le même pour le rang.
        s = lh('ICON_SMALL')
        name_rows = [wrap(e[2].upper(), 'BODY', cw - 2 * SMALL) for e in items]
        names_h = max(len(rr) for rr in name_rows) * lh('BODY')
        fonts = [fit_value(e[1], cw - 2 * SMALL, ch - 2 * SMALL - names_h - ONE) for e in items]
        font = max(fonts, key=['DIGITS', 'VALUE', 'HEADLINE', 'TITLE'].index)
        for (cx, cy, cw_, ch_), (icon, value, name), rows in zip(cells, items, name_rows):
            g.block(cx, cy, cw_, ch_, CARD, r=SMALL)
            g.icon(cx + SMALL + s // 2, cy + SMALL + s // 2, icon, 'ICON_SMALL',
                   AMBER if icon == 'calendar' else MUTED)
            # Le nom en haut à droite de l'icône, la valeur en bas, posée sur la ligne de base du bas de la tuile.
            ny = cy + SMALL + (s - lh('BODY')) // 2
            for row in rows[:1]:
                caps(g, cx + SMALL + s + ONE, ny + ascent('BODY'), row, 'BODY', MUTED, w=cw_ - 2 * SMALL - s - ONE)
            for k2, row in enumerate(rows[1:]):
                caps(g, cx + SMALL + s + ONE, ny + (k2 + 1) * lh('BODY') + ascent('BODY'), row, 'BODY', MUTED,
                     w=cw_ - 2 * SMALL - s - ONE)
            base = cy + ch_ - SMALL - (lh(font) - ascent(font)) + 2
            draw_value(g, cx + SMALL, base, value, font, AMBER if icon == 'calendar' else INK)


def screensaver(music):
    g = Glass()
    y = header(g, music)
    bottom = band(g) - ONE if music else H - M
    gap = ONE if music else SMALL
    screensaver_tiles(g, M, y, W - 2 * M, bottom - y, gap)
    return g


def main():
    os.makedirs(OUT, exist_ok=True)
    cells = []
    for name, fn, sub in (('minimal', minimal, 'Glance Minimal (v3)'),
                          ('screensaver', screensaver, 'Glance Screensaver (v2), tuiles neutres')):
        for music in (True, False):
            g = fn(music)
            st = 'lecture' if music else 'sans_musique'
            g.save('page_%s_%s' % (name, st))
            cells.append((g.im, '%s · %s' % (sub.split(' (')[0], 'en lecture' if music else 'sans musique'), sub))
    v1.planche(cells, 'planche_v6', 4, 0.75)


if __name__ == '__main__':
    main()
