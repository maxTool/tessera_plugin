"""design/v3 : la météo toujours visible sur une ligne, avec une icône colorée selon son état, et des tuiles dont le
nombre de rangs et les proportions suivent le nombre d'entités (1 à 6). Waveshare ESP32-S3-Touch-LCD-4B (480x480),
marge ui::mm(1).

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

Reprend les primitives de ../v1/maquettes.py et les cartes de l'heure de ../v2/maquettes.py.
"""
import importlib.util
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) == 2:
    sys.argv.append(HERE)  # les images de v1 (Glass.save, planche) s'écrivent ici


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


v1 = load('v1', os.path.join(HERE, '..', 'v1', 'maquettes.py'))
v1.use('4b')
v2 = load('v2', os.path.join(HERE, '..', 'v2', 'maquettes.py'))
from_v1 = ('Glass', 'mm', 'lh', 'tw', 'chip', 'badge', 'progress', 'keys', 'annotate', 'planche', 'SONG', 'CARD',
           'INK', 'MUTED', 'SUBTLE', 'TRACK', 'ACCENT', 'ALERT', 'ROLE', 'ICONS')
globals().update({k: getattr(v1, k) for k in from_v1})
W, H, M, GAP, SMALL, KEY = v1.W, v1.H, v1.M, v1.GAP, v1.SMALL, v1.KEY
ONE = mm(1)
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE
AMBER = v2.COLOURS[0][3]
PURPLE = (0x92, 0x6B, 0xC7)
ROLE.update({AMBER: 'MARK_AMBER', PURPLE: 'MARK_PURPLE'})

# ---- La météo -----------------------------------------------------------------------------------------------------
# L'état de Home Assistant -> (icône du jeu de Tessera, couleur par rôle, libellé court du plugin, traduit). Pas de variante de nuit
# partiellement nuageuse dans le jeu : la même que de jour.
WEATHER = {
    'sunny': ('weather-sunny', AMBER, 'Ensoleillé'),
    'clear-night': ('weather-night', PURPLE, 'Nuit claire'),
    'partlycloudy': ('weather-partly-cloudy', AMBER, 'Éclaircies'),
    'cloudy': ('weather-cloudy', INK, 'Nuageux'),
    'fog': ('weather-fog', MUTED, 'Brouillard'),
    'rainy': ('weather-rainy', ACCENT, 'Pluie'),
    'pouring': ('weather-pouring', ACCENT, 'Averses'),
    'snowy': ('weather-snowy', INK, 'Neige'),
    'snowy-rainy': ('weather-snowy-rainy', ACCENT, 'Neige fondue'),
    'hail': ('weather-hail', INK, 'Grêle'),
    'lightning': ('weather-lightning', AMBER, 'Orage'),
    'lightning-rainy': ('weather-lightning-rainy', AMBER, 'Orage, pluie'),
    'windy': ('weather-windy', INK, 'Venteux'),
    'windy-variant': ('weather-windy', INK, 'Vent, nuages'),
    'exceptional': ('alert-circle-outline', ALERT, 'Exceptionnel'),
}
ICONS.update({'weather-sunny': 0xF0599, 'weather-night': 0xF0594, 'weather-cloudy': 0xF0590, 'weather-fog': 0xF0591,
              'weather-hail': 0xF0592, 'weather-lightning': 0xF0593, 'weather-lightning-rainy': 0xF067E,
              'weather-pouring': 0xF0596, 'weather-rainy': 0xF0597, 'weather-snowy': 0xF0598,
              'weather-snowy-rainy': 0xF067F, 'weather-windy': 0xF059D, 'alert-circle-outline': 0xF05D6,
              'water-percent': 0xF058E, 'door-closed': 0xF081B})
METEO = dict(state='partlycloudy', temperature='12 °C', humidity='78 %', wind='15 km/h')

# Les entités, sans la météo, qui a sa ligne à elle.
ENT = [('Salon', '21,5 °C', 'thermometer', ''), ('Lampe salon', 'Allumée', 'lightbulb', 'on'),
       ('Chambre', '19 °C', 'thermometer', ''), ('Cuisine', 'Éteinte', 'lightbulb', ''),
       ('Extérieur', '8,2 °C', 'thermometer', ''), ("Porte d'entrée", 'Fermée', 'door-closed', '')]


def weather_icon(g, cx, cy, state, font='ICON', name='icône météo'):
    icon, colour, _ = WEATHER[state]
    g.icon(cx, cy, icon, font, colour, name=name)


# ---- Les tuiles ---------------------------------------------------------------------------------------------------
LEAST = lh('TITLE') + lh('BODY') + 2   # la plus petite tuile : une valeur en TITLE et son nom
TARGET = 2.2                            # les proportions visées d'une tuile : un peu plus de deux fois plus large
MIN_W = mm(18)                          # la tuile la plus étroite : sa valeur en TITLE et son nom sans coupure


def rows_for(n, w, h, gap):
    """Les rangs de `n` tuiles dans `w` x `h` : 1, 2 ou 3 rangs, les plus pleins en haut, chacun sur toute la
    largeur. On garde celui dont la tuile la plus étroite est la plus proche de TARGET, parmi ceux où une tuile tient."""
    best, best_score = [n], None
    for r in range(1, min(n, 3) + 1):
        counts = [n // r + (1 if i < n % r else 0) for i in range(r)]
        ch = (h - (r - 1) * gap) // r
        if ch < LEAST:
            continue
        cw = (w - (max(counts) - 1) * gap) // max(counts)
        score = abs(math.log(cw / ch / TARGET)) + (10 if cw < MIN_W else 0)
        if best_score is None or score < best_score:
            best, best_score = counts, score
    return best


def tiles(g, items, x, y, w, h, gap):
    counts = rows_for(len(items), w, h, gap)
    ch = (h - (len(counts) - 1) * gap) // len(counts)
    i = 0
    for r, k in enumerate(counts):
        cw = (w - (k - 1) * gap) // k
        for c in range(k):
            chip(g, x + c * (cw + gap), y + r * (ch + gap), cw, ch, items[i], i, big=True)
            i += 1
    return counts


# ---- Les parties de la page ---------------------------------------------------------------------------------------
def cards_small(g):
    w, h = v2.flip(g, M, M, 'DIGITS', ONE, SMALL, AMBER)
    return w, h


def band(g, state):
    pad, cover = SMALL, mm(10)
    band_h = pad + cover + SMALL + lh('BODY') + SMALL + KEY + pad
    by = H - M - band_h
    aw = W - 2 * M
    g.block(M, by, aw, band_h, CARD, r=GAP, name='bandeau')
    g.cover(M + pad, by + pad, cover, mm(1.5))
    tx, tw_ = M + pad + cover + SMALL, aw - 2 * pad - cover - SMALL
    badge(g, tx, by + pad - mm(0.5), tw_, state)
    g.label(tx, by + pad + lh('BODY') - mm(0.5), SONG['title'] + ' · ' + SONG['artist'], 'TITLE', INK, w=tw_,
            name='titre · artiste')
    py = by + pad + cover + SMALL
    progress(g, M + pad, py, aw - 2 * pad, SONG, times='sides')
    keys(g, M + pad, py + lh('BODY') + SMALL, aw - 2 * pad, KEY, state, volume=True)
    return by


def weather_inline(g, x, y, w, align='right', with_text=True):
    """La météo sur une ligne : l'icône en ICON dans la couleur de son état, la température en HEADLINE, l'état en
    BODY_LARGE. Rend la hauteur de la ligne."""
    icon, colour, text = WEATHER[METEO['state']]
    s = lh('ICON')
    line = max(s, lh('HEADLINE'))
    head = s + ONE + tw(METEO['temperature'], 'HEADLINE')
    # L'état prend la place qui reste, coupé de points au besoin ; sans place, il ne s'écrit pas.
    full = tw(text, 'BODY_LARGE')
    text_w = min(full, w - head - SMALL) if with_text else 0
    with_text = with_text and (text_w >= full or text_w >= tw('Abc…', 'BODY_LARGE'))
    parts_w = head + (SMALL + text_w if with_text else 0)
    x0 = x + w - parts_w if align == 'right' else (x + (w - parts_w) / 2 if align == 'center' else x)
    weather_icon(g, x0 + s // 2, y + line // 2, METEO['state'])
    tx = x0 + s + ONE
    g.label(tx, y + (line - lh('HEADLINE')) // 2, METEO['temperature'], 'HEADLINE', INK, name='température')
    if with_text:
        tx += tw(METEO['temperature'], 'HEADLINE') + SMALL
        g.label(tx, y + (line - lh('BODY_LARGE')) // 2 + 1, text, 'BODY_LARGE', MUTED, w=text_w, name='état météo')
    g.zone('ligne météo', x0, y, parts_w, line, 'ICON couleur de l\'état, HEADLINE INK, BODY_LARGE MUTED')
    return line


def weather_strip(g, y):
    """B : le bandeau météo, CARD sur toute la largeur : icône, température, état ; humidité et vent à droite."""
    aw = W - 2 * M
    h = lh('ICON') + 2 * ONE
    g.block(M, y, aw, h, CARD, r=SMALL, name='bandeau météo')
    s = lh('ICON_SMALL')
    right_w = sum(s + ONE + tw(v, 'BODY_LARGE') for v in (METEO['wind'], METEO['humidity'])) + GAP
    weather_inline(g, M + SMALL, y + ONE, aw - 2 * SMALL - right_w, align='left')
    # À droite : l'humidité et le vent, en BODY_LARGE MUTED, chacun derrière son icône en ICON_SMALL.
    x = M + aw - SMALL
    for icon, value in (('weather-windy', METEO['wind']), ('water-percent', METEO['humidity'])):
        vw = tw(value, 'BODY_LARGE')
        x -= vw
        g.label(x, y + (h - lh('BODY_LARGE')) // 2 + 1, value, 'BODY_LARGE', MUTED)
        x -= ONE + s
        g.icon(x + s // 2, y + h // 2, icon, 'ICON_SMALL', MUTED)
        x -= GAP
    g.zone('humidité et vent', x + GAP, y, M + aw - SMALL - x - GAP, h, 'ICON_SMALL MUTED, BODY_LARGE MUTED')
    return h


# ---- Les deux pistes ----------------------------------------------------------------------------------------------
def page_a(n, music):
    """A · Météo dans l'en-tête."""
    g = Glass()
    aw = W - 2 * M
    if music:
        w, h = cards_small(g)
        rx, rw = M + w + GAP, aw - w - GAP
        line = max(lh('ICON'), lh('HEADLINE'))
        top = M + (h - lh('BODY_LARGE') - line) // 2
        g.label(rx, top, v1.WEEKDAY + ' ' + v1.DAY, 'BODY_LARGE', MUTED, w=rw, align='right', name='date')
        weather_inline(g, rx, top + lh('BODY_LARGE'), rw)
        by = band(g, 'playing')
        y = M + h + ONE
        tiles(g, ENT[:n], M, y, aw, by - ONE - y, ONE)
        return g
    w, h = v2.flip(g, 0, 0, 'DIGITS_LARGE', SMALL, GAP, AMBER, dot=False)
    g = Glass()
    v2.flip(g, (W - w) // 2, M, 'DIGITS_LARGE', SMALL, GAP, AMBER)
    y = M + h + SMALL
    # La date à gauche, la météo à droite, sur la même ligne.
    date_w = tw(v1.DATE, 'BODY_LARGE')
    line = max(lh('ICON'), lh('HEADLINE'))
    g.label(M + ONE, y + (line - lh('BODY_LARGE')) // 2 + 1, v1.DATE, 'BODY_LARGE', MUTED, name='date')
    weather_inline(g, M + ONE + date_w + GAP, y, aw - 2 * ONE - date_w - GAP)
    y += line + SMALL
    tiles(g, ENT[:n], M, y, aw, H - M - y, SMALL)
    return g


def page_b(n, music):
    """B · Bandeau météo pleine largeur sous l'heure."""
    g = Glass()
    aw = W - 2 * M
    if music:
        w, h = cards_small(g)
        rx, rw = M + w + GAP, aw - w - GAP
        top = M + (h - 2 * lh('BODY_LARGE')) // 2
        g.label(rx, top, v1.WEEKDAY, 'BODY_LARGE', INK, w=rw, align='right', name='jour')
        g.label(rx, top + lh('BODY_LARGE'), v1.DAY, 'BODY_LARGE', MUTED, w=rw, align='right', name='date')
        y = M + h + ONE
        y += weather_strip(g, y) + ONE
        by = band(g, 'playing')
        tiles(g, ENT[:n], M, y, aw, by - ONE - y, ONE)
        return g
    w, h = v2.flip(g, 0, 0, 'DIGITS_LARGE', SMALL, GAP, AMBER, dot=False)
    g = Glass()
    v2.flip(g, (W - w) // 2, M, 'DIGITS_LARGE', SMALL, GAP, AMBER)
    y = M + h + ONE
    g.label(M, y, v1.DATE, 'BODY_LARGE', MUTED, w=aw, align='center', name='date')
    y += lh('BODY_LARGE') + ONE
    y += weather_strip(g, y) + SMALL
    tiles(g, ENT[:n], M, y, aw, H - M - y, SMALL)
    return g


def nuancier():
    """Chaque état de la météo : son icône dans sa couleur, sur une tuile CARD."""
    from PIL import Image, ImageDraw
    cw, ch, cols = 230, 84, 3
    rows = (len(WEATHER) + cols - 1) // cols
    g = Glass()
    g.im = Image.new('RGB', (cols * cw + (cols + 1) * 10, rows * ch + (rows + 1) * 10), (0, 0, 0))
    g.d = ImageDraw.Draw(g.im)
    for i, (state, (icon, colour, text)) in enumerate(WEATHER.items()):
        x, y = 10 + (i % cols) * (cw + 10), 10 + (i // cols) * (ch + 10)
        g.block(x, y, cw, ch, CARD, r=SMALL)
        g.icon(x + 13 + lh('ICON') // 2, y + ch // 2, icon, 'ICON', colour)
        g.label(x + 13 + lh('ICON') + SMALL, y + 12, text, 'TITLE', INK, w=cw - 70)
        g.label(x + 13 + lh('ICON') + SMALL, y + 12 + lh('TITLE'), state, 'BODY', MUTED)
        g.label(x + 13 + lh('ICON') + SMALL, y + 12 + lh('TITLE') + lh('BODY'), ROLE[colour], 'BODY', SUBTLE)
    g.im.save(os.path.join(OUT, 'nuancier_meteo.png'))


def main():
    os.makedirs(OUT, exist_ok=True)
    md = ['# Grilles cotées v3 (480x480, Waveshare 4B, marge 7 px)', '',
          'Généré par `maquettes.py`. Mêmes conventions que `../v1/cotes.md`.', '']
    for key, title, fn in (('a', 'A · Météo dans l\'en-tête', page_a), ('b', 'B · Bandeau météo', page_b)):
        cells = []
        for music in (True, False):
            for n in range(1, 7):
                g = fn(n, music)
                st = 'lecture' if music else 'sans_musique'
                g.save('page_%s_%s_%d' % (key, st, n))
                cells.append((g.im, '%s · %d entité%s' % (title, n, 's' if n > 1 else ''),
                              ('en lecture' if music else 'sans musique') + ' · rangs %s' % '+'.join(
                                  str(c) for c in rows_for(n, *area(fn, n, music)))))
                if n == 6:
                    md += ['## %s · %s · 6 entités' % (title, 'en lecture' if music else 'sans musique'), '',
                           '| Zone | x | y | w | h | Détail |', '|---|---:|---:|---:|---:|---|']
                    md += ['| %s%s | %d | %d | %d | %d | %s |' % (z, ' (tactile)' if t else '', x, y, w, h, d)
                           for z, x, y, w, h, d, t in g.zones]
                    md.append('')
        planche(cells, 'planche_%s' % key, 6, 0.75)
    nuancier()
    with open(os.path.join(OUT, 'cotes.md'), 'w') as f:
        f.write('\n'.join(md) + '\n')


def area(fn, n, music):
    """La taille de la zone des tuiles d'une page (pour la légende des planches)."""
    g = fn(n, music)
    zs = [z for z in g.zones if z[0].startswith('entité')]
    x0 = min(z[1] for z in zs)
    y0 = min(z[2] for z in zs)
    x1 = max(z[1] + z[3] for z in zs)
    y1 = max(z[2] + z[4] for z in zs)
    return x1 - x0, y1 - y0, ONE if music else SMALL


if __name__ == '__main__':
    main()
