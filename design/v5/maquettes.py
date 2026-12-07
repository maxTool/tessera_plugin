"""design/v5 : quatre directions de couleurs (et deux de disposition) pour la page de veille, à partir des photos de
l'écran réel (veille_v2 0.3.1, Waveshare ESP32-S3-Touch-LCD-4B, 480x480) et de ses vraies données.

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

Chaque couleur est une de celles que le plugin sait déjà donner (options clock_colour, date_colour, tile_colour,
text_colour et « #texte/fond » des lignes de la liste Tuiles) : les rôles sombres du thème de Tessera, les fonds
vert, violet et rouge à 30 % sur le noir. Les pistes A et B se règlent sans toucher au code ; C et D changent aussi la
disposition (bandeau musique compact, entités en liste).
"""
import importlib.util
import math
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) == 2:
    sys.argv.append(HERE)
spec = importlib.util.spec_from_file_location('v1', os.path.join(HERE, '..', 'v1', 'maquettes.py'))
v1 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v1)
v1.use('4b')
spec = importlib.util.spec_from_file_location('v2', os.path.join(HERE, '..', 'v2', 'maquettes.py'))
v2 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v2)
Glass, mm, lh, tw, F = v1.Glass, v1.mm, v1.lh, v1.tw, v1.F
W, H, M, GAP, SMALL, KEY, BAR = v1.W, v1.H, v1.M, v1.GAP, v1.SMALL, v1.KEY, v1.BAR
ONE = mm(1)
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE

# ---- Les couleurs que le plugin sait donner (valeurs sombres de theme.h) ------------------------------------------
INK, MUTED, LINE, CARD, RAISED, ACCENT = v1.INK, v1.MUTED, v1.LINE, v1.CARD, v1.RAISED, v1.ACCENT
HUE = {'amber': (0xFF, 0xC1, 0x07), 'white': INK, 'blue': ACCENT, 'green': (0x4C, 0xAF, 0x50),
       'purple': (0x92, 0x6B, 0xC7), 'red': (0xF4, 0x43, 0x36), 'muted': MUTED}


def tint(rgb, a=0.30):
    return tuple(round(c * a) for c in rgb)


GROUND = {'card': CARD, 'raised': RAISED, 'blue': (0x12, 0x38, 0x4A), 'amber': (0x48, 0x3B, 0x16),
          'green': tint(HUE['green']), 'purple': tint(HUE['purple']), 'red': tint((0xB2, 0x3A, 0x26)), 'none': None}
for name, rgb in list(HUE.items()) + list(GROUND.items()):
    if rgb:
        v1.ROLE.setdefault(rgb, name)
v1.ICONS.update({'sun-wireless': 0xF17FE, 'package-up': 0xF03D5, 'calendar': 0xF00ED, 'water-percent': 0xF058E,
                 'weather-cloudy': 0xF0590})

# ---- Les vraies données des photos --------------------------------------------------------------------------------
TIME = ('16', '57')
WEEKDAY, DAY, DATE = 'Lundi', '7 décembre', 'Lundi 7 décembre'
METEO = ('weather-cloudy', '-0,1 °C', 'Nuageux')
# (icône, valeur, nom, catégorie, ton) ; les trois premières sans nom, comme sur l'écran.
ENT = [('thermometer', '20,5 °C', 'Salon', 'temp', ''), ('water-percent', '38,4 %', 'Humidité', 'eau', ''),
       ('sun-wireless', '23,2 lx', 'Luminosité', 'lumiere', ''), ('package-up', 'À jour', 'Core', 'systeme', ''),
       ('calendar', '16:00', 'Kiné', 'agenda', '')]
SONG = dict(title='S6E16 : Plutôt Call Center #3', artist='Plutôt Caustique', pos=47 * 60 + 28,
            dur=1 * 3600 + 50 * 60 + 25)


def hms(s):
    h, r = divmod(s, 3600)
    return '%d:%02d:%02d' % (h, r // 60, r % 60) if h else '%d:%02d' % divmod(s, 60)


# ---- Les quatre directions ----------------------------------------------------------------------------------------
# tiles(cat) -> (fond, texte de la valeur, texte du nom, icône) ; None pour le nom : MUTED.
DESIGNS = [
    dict(key='a_ambre', title='A · Ambre de nuit', sub='teinte chaude unique · réglable aujourd\'hui',
         clock='amber', date='amber', names=(False, False, False, True, True), layout='tiles', band='full',
         tiles=lambda cat: ('amber', 'amber', 'amber') if cat == 'agenda' else ('card', 'amber', None),
         settings='Couleur de l\'heure : ambre · jour et date : ambre · fond des tuiles : carte · texte : ambre ; '
                  'ligne « Kiné = #amber/amber »'),
    dict(key='b_glacier', title='B · Bleu glacier', sub='froid et calme · réglable aujourd\'hui',
         clock='white', date='blue', names=(False, False, False, True, True), layout='tiles', band='full',
         tiles=lambda cat: ('raised', 'blue', 'blue') if cat == 'agenda' else ('blue', 'white', None),
         settings='heure : blanc · jour et date : bleu · fond des tuiles : bleu · texte : blanc ; '
                  'ligne « Kiné = #blue/raised »'),
    dict(key='c_jardin', title='C · Jardin', sub='ton sur ton par famille · bandeau compact',
         clock='green', date='green', names=(True, True, True, True, True), layout='tiles', band='compact',
         tiles=lambda cat: {'temp': ('amber', 'amber', 'amber'), 'eau': ('blue', 'blue', 'blue'),
                            'lumiere': ('purple', 'purple', 'purple'), 'systeme': ('green', 'green', 'green'),
                            'agenda': ('red', 'red', 'red')}[cat],
         settings='heure : vert · jour et date : vert ; lignes « Salon = #amber/amber », « Humidité = #blue/blue », '
                  '« Luminosité = #purple/purple », « Core = #green/green », « Kiné = #red/red » '
                  '(+ code : bandeau compact)'),
    dict(key='d_minimal', title='D · Minimal', sub='sans fonds, en liste · le plus sombre',
         clock='white', date='white', names=(True, True, True, True, True), layout='list', band='compact',
         tiles=lambda cat: ('none', 'white', None) if cat != 'agenda' else ('none', 'amber', 'amber'),
         settings='heure : blanc · jour et date : blanc · fond des tuiles : aucun · texte : '
                  'blanc ; ligne « Kiné = #amber » (+ code : liste et bandeau compact)'),
]


# ---- L'en-tête ----------------------------------------------------------------------------------------------------
def header(g, d, music):
    aw = W - 2 * M
    clock = HUE[d['clock']]
    date = HUE[d['date']]
    icon, temp, words = METEO
    if music:
        w, h = v2.flip(Glass(), 0, 0, 'DIGITS', ONE, SMALL, clock, dot=False)
        x = (W - w) // 2
        flip_time(g, x, M, 'DIGITS', ONE, SMALL, clock)
        # À gauche la météo (icône sur température), à droite le jour sur la date.
        top = M + (h - lh('ICON') - lh('HEADLINE')) // 2
        g.icon(M + lh('ICON') // 2, top + lh('ICON') // 2, icon, 'ICON', INK, name='icône météo')
        g.label(M, top + lh('ICON'), temp, 'HEADLINE', INK, name='température')
        rx, rw = x + w + GAP, M + aw - x - w - GAP
        top = M + (h - 2 * lh('BODY_LARGE')) // 2
        g.label(rx, top, WEEKDAY, 'BODY_LARGE', date, w=rw, align='right', name='jour')
        g.label(rx, top + lh('BODY_LARGE'), DAY, 'BODY_LARGE', date, w=rw, align='right', name='date')
        return M + h + ONE
    w, h = v2.flip(Glass(), 0, 0, 'DIGITS_LARGE', SMALL, GAP, clock, dot=False)
    flip_time(g, (W - w) // 2, M, 'DIGITS_LARGE', SMALL, GAP, clock)
    y = M + h + ONE
    line = max(lh('ICON'), lh('HEADLINE'))
    g.icon(M + ONE + lh('ICON') // 2, y + line // 2, icon, 'ICON', INK, name='icône météo')
    x = M + ONE + lh('ICON') + ONE
    g.label(x, y + (line - lh('HEADLINE')) // 2, temp, 'HEADLINE', INK, name='température')
    x += tw(temp, 'HEADLINE') + SMALL
    g.label(x, y + (line - lh('BODY_LARGE')) // 2 + 1, words, 'BODY_LARGE', MUTED, name='état météo')
    g.label(M, y + (line - lh('BODY_LARGE')) // 2 + 1, DATE, 'BODY_LARGE', date, w=aw - ONE, align='right',
            name='jour et date')
    return y + line + SMALL


def flip_time(g, x, y, font, pad, gap, colour):
    """Les cartes de l'heure de v2, avec l'heure des photos."""
    saved = v2.TIME_H, v2.TIME_M
    v2.TIME_H, v2.TIME_M = TIME
    v2.flip(g, x, y, font, pad, gap, colour)
    v2.TIME_H, v2.TIME_M = saved


# ---- Les entités --------------------------------------------------------------------------------------------------
LEAST = lh('TITLE') + lh('BODY') + 2


def rows_for(n, w, h, gap):
    best, best_score = [n], None
    for r in range(1, min(n, 3) + 1):
        counts = [n // r + (1 if i < n % r else 0) for i in range(r)]
        ch = (h - (r - 1) * gap) // r
        if ch < LEAST:
            break
        cw = (w - (max(counts) - 1) * gap) // max(counts)
        score = abs(math.log(cw / ch / 2.2)) + (10 if cw < mm(18) else 0)
        if best_score is None or score < best_score:
            best, best_score = counts, score
    return best


def kind_of(w, h):
    if w >= mm(24):
        return 'wide'
    return 'stacked' if h >= lh('ICON_SMALL') + lh('HEADLINE') + lh('BODY') + 3 * ONE else 'compact'


def room(kind, w, h):
    if kind == 'compact':
        p = ONE * 6 // 5
        return w - p - (p + lh('ICON_SMALL') + ONE)
    if kind == 'stacked':
        return w - 2 * ONE
    disc = min(h - 2 * SMALL, ONE * 13 // 2)
    return w - SMALL - (SMALL + disc + SMALL)


def value_font(kind, w, h, value, named):
    nh = lh('BODY') if named else 0
    for f in ('VALUE', 'HEADLINE'):
        around = lh('ICON_SMALL') + 2 * ONE if kind == 'stacked' else (2 * SMALL if kind == 'wide' and f == 'VALUE'
                                                                       else 2)
        if tw(value, f) <= room(kind, w, h) and lh(f) + nh + around <= h:
            return f
    return 'TITLE'


ORDER = ['VALUE', 'HEADLINE', 'TITLE']


def tiles(g, d, x, y, w, h, gap):
    counts = rows_for(len(ENT), w, h, gap)
    ch = (h - (len(counts) - 1) * gap) // len(counts)
    cells, i = [], 0
    for r, k in enumerate(counts):
        cw = (w - (k - 1) * gap) // k
        for c in range(k):
            cells.append((x + c * (cw + gap), y + r * (ch + gap), cw, ch, r))
            i += 1
    fonts = []
    for (cx, cy, cw, chh, r), e, named in zip(cells, ENT, d['names']):
        fonts.append(value_font(kind_of(cw, chh), cw, chh, e[1], named))
    row_font = {}
    for (cx, cy, cw, chh, r), f in zip(cells, fonts):
        row_font[r] = max(row_font.get(r, 'VALUE'), f, key=ORDER.index)
    for (cx, cy, cw, chh, r), e, named in zip(cells, ENT, d['names']):
        tile(g, d, cx, cy, cw, chh, e, named, row_font[r])


def tile(g, d, x, y, w, h, e, named, vf):
    icon, value, name, cat, tone = e
    ground, text, icon_hue = d['tiles'](cat)
    gr = GROUND[ground]
    if gr:
        g.block(x, y, w, h, gr, r=SMALL)
    g.zone('tuile ' + name, x, y, w, h, 'fond %s, texte %s, %s' % (ground, text, vf))
    tc = HUE[text]
    nc = tc if text != 'white' else MUTED
    kind = kind_of(w, h)
    nh = lh('BODY') if named else 0
    vh = lh(vf)
    ic = HUE[icon_hue] if icon_hue else (INK if kind == 'wide' else MUTED)
    if kind == 'compact':
        p, s = ONE * 6 // 5, lh('ICON_SMALL')
        g.icon(x + p + s // 2, y + h // 2, icon, 'ICON_SMALL', ic)
        tx = x + p + s + ONE
        top = y + (h - vh - nh) // 2
        g.label(tx, top, value, vf, tc, w=x + w - p - tx)
        if named:
            g.label(tx, top + vh, name, 'BODY', nc, w=x + w - p - tx)
    elif kind == 'stacked':
        top = y + (h - (lh('ICON_SMALL') + vh + nh)) // 2
        g.icon(x + w // 2, top + lh('ICON_SMALL') // 2, icon, 'ICON_SMALL', ic)
        g.label(x + ONE, top + lh('ICON_SMALL'), value, vf, tc, w=w - 2 * ONE, align='center')
        if named:
            g.label(x + ONE, top + lh('ICON_SMALL') + vh, name, 'BODY', nc, w=w - 2 * ONE, align='center')
    else:
        disc = min(h - 2 * SMALL, ONE * 13 // 2)
        cx, cy = x + SMALL + disc // 2, y + h // 2
        g.d.ellipse([cx - disc // 2, cy - disc // 2, cx + disc // 2 - 1, cy + disc // 2 - 1],
                    fill=GROUND[ground] and tuple(min(255, c + 22) for c in GROUND[ground]) or v1.TRACK)
        g.icon(cx, cy, icon, 'ICON_SMALL', ic)
        tx = x + SMALL + disc + SMALL
        top = y + (h - vh - nh) // 2
        g.label(tx, top, value, vf, tc, w=x + w - SMALL - tx)
        if named:
            g.label(tx, top + vh, name, 'BODY', nc, w=x + w - SMALL - tx)


def as_list(g, d, x, y, w, h):
    """D : une ligne par entité, filets entre elles : icône, nom à gauche, valeur à droite."""
    n = len(ENT)
    rh = h // n
    vf = 'HEADLINE' if rh >= lh('HEADLINE') + ONE else 'TITLE'
    s = lh('ICON_SMALL')
    for i, e in enumerate(ENT):
        icon, value, name, cat, tone = e
        ground, text, icon_hue = d['tiles'](cat)
        yy = y + i * rh
        if i:
            g.block(x + s + SMALL, yy, w - s - SMALL, 1, LINE)
        cy = yy + rh // 2
        g.icon(x + s // 2, cy, icon, 'ICON_SMALL', HUE[icon_hue] if icon_hue else MUTED)
        g.label(x + s + SMALL, cy - lh('BODY_LARGE') // 2, name, 'BODY_LARGE', MUTED, w=w // 2)
        g.label(x, cy - lh(vf) // 2, value, vf, HUE[text], w=w, align='right')
        g.zone('ligne ' + name, x, yy, w, rh, 'icône ICON_SMALL, nom BODY_LARGE MUTED, valeur %s %s' % (vf, text))


# ---- Le bandeau musique -------------------------------------------------------------------------------------------
def band(g, compact):
    aw = W - 2 * M
    pad, cover = SMALL, mm(10)
    if compact:
        band_h = pad + cover + ONE + BAR + SMALL + KEY + pad
    else:
        band_h = pad + cover + SMALL + lh('BODY') + SMALL + KEY + pad
    by = H - M - band_h
    g.block(M, by, aw, band_h, CARD, r=GAP, name='bandeau')
    g.cover(M + pad, by + pad, cover, mm(1.5))
    tx, tw_ = M + pad + cover + SMALL, aw - 2 * pad - cover - SMALL
    s = lh('ICON_SMALL')
    g.icon(tx + s // 2, by + pad + lh('BODY') // 2, 'spotify', 'ICON_SMALL', v1.GOOD)
    if compact:
        # Compact : « Spotify » et les durées sur la première ligne, le titre puis l'artiste dessous, une barre fine.
        g.label(tx + s + ONE, by + pad, 'Spotify', 'BODY', MUTED)
        times = '%s / %s' % (hms(SONG['pos']), hms(SONG['dur']))
        g.label(tx, by + pad, times, 'BODY', MUTED, w=tw_, align='right', name='durées')
        g.label(tx, by + pad + lh('BODY'), SONG['title'], 'TITLE', INK, w=tw_, name='titre')
        g.label(tx, by + pad + lh('BODY') + lh('TITLE'), SONG['artist'], 'BODY', MUTED, w=tw_, name='artiste')
        py = by + pad + cover + ONE
        g.block(M + pad, py, aw - 2 * pad, BAR, v1.TRACK, r=BAR // 2)
        g.block(M + pad, py, round((aw - 2 * pad) * SONG['pos'] / SONG['dur']), BAR, ACCENT, r=BAR // 2)
        ky = py + BAR + SMALL
    else:
        g.label(tx + s + ONE, by + pad, 'Spotify', 'BODY', MUTED)
        g.label(tx, by + pad + lh('BODY'), SONG['title'] + ' · ' + SONG['artist'], 'TITLE', INK, w=tw_)
        py = by + pad + cover + SMALL
        inner = aw - 2 * pad
        tw2 = int(tw('0:00:00', 'BODY')) + SMALL
        g.label(M + pad, py, hms(SONG['pos']), 'BODY', MUTED, w=tw2 - SMALL, align='right')
        g.label(M + pad + inner - tw2 + SMALL, py, hms(SONG['dur']), 'BODY', MUTED)
        bx, bw = M + pad + tw2, inner - 2 * tw2
        bar_y = py + (lh('BODY') - BAR) // 2
        g.block(bx, bar_y, bw, BAR, v1.TRACK, r=BAR // 2)
        g.block(bx, bar_y, round(bw * SONG['pos'] / SONG['dur']), BAR, ACCENT, r=BAR // 2)
        ky = py + lh('BODY') + SMALL
    v1.keys(g, M + pad, ky, aw - 2 * pad, KEY, 'playing', volume=False, gap=GAP)
    return by


def page(d, music):
    g = Glass()
    aw = W - 2 * M
    y = header(g, d, music)
    bottom = band(g, d['band'] == 'compact') - ONE if music else H - M
    gap = ONE if music else SMALL
    if d['layout'] == 'list':
        as_list(g, d, M + ONE, y, aw - 2 * ONE, bottom - y)
    else:
        tiles(g, d, M, y, aw, bottom - y, gap)
    return g


def main():
    os.makedirs(OUT, exist_ok=True)
    cells, md = [], ['# Directions v5 (480x480, Waveshare 4B)', '',
                     'Généré par `maquettes.py`. Les réglages qui donnent chaque direction avec veille_v2 0.3.1.', '']
    for d in DESIGNS:
        for music in (True, False):
            g = page(d, music)
            st = 'lecture' if music else 'sans_musique'
            g.save('page_%s_%s' % (d['key'], st))
            cells.append((g.im, '%s · %s' % (d['title'], 'en lecture' if music else 'sans musique'), d['sub']))
        md += ['## %s' % d['title'], '', d['sub'] + '.', '', 'Réglages : ' + d['settings'] + '.', '']
    v1.planche(cells, 'planche_v5', 4, 0.75)
    with open(os.path.join(OUT, 'reglages.md'), 'w') as f:
        f.write('\n'.join(md) + '\n')


if __name__ == '__main__':
    main()
