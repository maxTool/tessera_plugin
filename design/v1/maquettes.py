"""Maquettes 480x480 de la page de veille unique du plugin « veille » (design/v1) : heure et date, entités, bandeau
Spotify, dans trois états (lecture, pause, sans musique), en trois pistes, avec leurs grilles cotées.

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

<dossier_polices_tessera> est le dossier `fonts/` du dépôt Tessera (MaxGramser/homeassistant_espscreen) : Roboto 400,
500 et 700 et materialdesignicons-webfont.ttf, les polices que l'écran embarque. Sortie par défaut : le dossier du
script. Produit les PNG, `cotes.md` (toutes les zones, en pixels, avec leur police) et les planches.

Valeurs réelles de l'écran Waveshare ESP32-S3-Touch-LCD-4B (look « standard », 170 dpi, LOOK_SCALE 1) : tailles des
polices de packages/looks/standard.yaml, couleurs sombres des rôles de theme.h, ui::mm(v) = round(v * 170 / 25.4).
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

W = H = 480
DPI = 170
HERE = os.path.dirname(os.path.abspath(__file__))
FONTS = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, '..', '..', '..', 'homeassistant_espscreen', 'fonts')
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE
COVER = os.path.join(HERE, '..', '..', 'veille_v1', 'preview', 'cover.png')


def mm(v):
    return round(v * DPI / 25.4)


# ---- Rôles du thème, valeurs sombres (components/smart_display/theme.h) -------------------------------------------
PAGE = (0, 0, 0)
CARD = (0x1A, 0x1A, 0x1A)
RAISED = (0x28, 0x28, 0x28)
TRACK = (0x2A, 0x2A, 0x2A)
LINE = (0x29, 0x29, 0x29)
INK = (0xDA, 0xDA, 0xDA)
MUTED = (0x99, 0x99, 0x99)
SUBTLE = (0x8A, 0x8A, 0x8A)
ACCENT = (0x0A, 0x93, 0xD2)
ACCENT_TINT = (0x12, 0x38, 0x4A)
ON_ACCENT = (0xFF, 0xFF, 0xFF)
ALERT = (0xF4, 0x43, 0x36)   # Tone::ALERT : ha::RED
GOOD = (0x4C, 0xAF, 0x50)    # Tone::GOOD : ha::GREEN
ROLE = {PAGE: 'PAGE', CARD: 'CARD', RAISED: 'RAISED', TRACK: 'TRACK', LINE: 'LINE', INK: 'INK', MUTED: 'MUTED',
        SUBTLE: 'SUBTLE', ACCENT: 'ACCENT', ACCENT_TINT: 'ACCENT_TINT', ON_ACCENT: 'ON_ACCENT', ALERT: 'ALERT',
        GOOD: 'GOOD'}

# ---- Polices de l'écran (packages/looks/standard.yaml, LOOK_SCALE 1) -------------------------------------------------
SPEC = {
    'DIGITS_LARGE': ('Roboto-500.ttf', 150),
    'DIGITS': ('Roboto-500.ttf', 64),
    'VALUE': ('Roboto-500.ttf', 38),
    'HEADLINE': ('Roboto-500.ttf', 27),
    'TITLE': ('Roboto-700.ttf', 18),
    'BODY_LARGE': ('Roboto-400.ttf', 21),
    'BODY': ('Roboto-400.ttf', 16),
    'ICON': ('materialdesignicons-webfont.ttf', 42),
    'ICON_SMALL': ('materialdesignicons-webfont.ttf', 26),
}
F = {k: ImageFont.truetype(os.path.join(FONTS, f), s) for k, (f, s) in SPEC.items()}


def lh(font):
    a, d = F[font].getmetrics()
    return a + d


def tw(text, font):
    return F[font].getlength(text)


# Icônes du jeu de Tessera (components/smart_display/tile_icon_names.h).
ICONS = {
    'thermometer': 0xF050F, 'lightbulb': 0xF0335, 'weather-partly-cloudy': 0xF0595, 'spotify': 0xF04C7,
    'play': 0xF040A, 'pause': 0xF03E4, 'skip-next': 0xF04AD, 'skip-previous': 0xF04AE, 'volume-plus': 0xF075D,
    'volume-minus': 0xF075E,
}

# ---- Données d'exemple -------------------------------------------------------------------------------------------
TIME, DATE, WEEKDAY, DAY = '21:47', 'Dimanche 6 décembre', 'Dimanche', '6 décembre'
# (nom, valeur, icône, ton) ; la météo en premier : son icône d'état et sa température.
ENT = [('Nuageux', '12 °C', 'weather-partly-cloudy', ''), ('Salon', '21,5 °C', 'thermometer', ''),
       ('Lampe salon', 'Allumée', 'lightbulb', 'on'), ('Chambre', '19 °C', 'thermometer', ''),
       ('Cuisine', 'Éteinte', 'lightbulb', ''), ('Extérieur', '8,2 °C', 'thermometer', '')]
SONG = dict(name='Spotify', title='Evening Drive', artist='Nova Coast', album='Coastlines', pos=81, dur=214)
STATES = [('lecture', 'playing'), ('pause', 'paused'), ('sans_musique', None)]

# ---- L'écran cible --------------------------------------------------------------------------------------
# Tailles des polices : packages/looks/standard.yaml ou compact.yaml multipliées par LOOK_SCALE (DPI / 170 ou / 143) ;
# DIGITS_LARGE d'après docs/FIRMWARE_API.md (73 px sur un CYD, environ 150 sur un 4", 270 sur un 10").
def sizes(scale, compact=False):
    base = dict(DIGITS=40, VALUE=22, HEADLINE=18, TITLE=11, BODY_LARGE=14, BODY=11, ICON=28, ICON_SMALL=18) \
        if compact else dict(DIGITS=64, VALUE=38, HEADLINE=27, TITLE=18, BODY_LARGE=21, BODY=16, ICON=42, ICON_SMALL=26)
    return {k: max(8, round(v * scale)) for k, v in base.items()}


BOARDS = {
    '4b': dict(name='Waveshare ESP32-S3-Touch-LCD-4B', W=480, H=480, dpi=170, pictures=True, margin=1,
               sizes=dict(sizes(1.0), DIGITS_LARGE=150)),
}
FILES = dict(DIGITS_LARGE='Roboto-500.ttf', DIGITS='Roboto-500.ttf', VALUE='Roboto-500.ttf',
             HEADLINE='Roboto-500.ttf', TITLE='Roboto-700.ttf', BODY_LARGE='Roboto-400.ttf', BODY='Roboto-400.ttf',
             ICON='materialdesignicons-webfont.ttf', ICON_SMALL='materialdesignicons-webfont.ttf')
PICTURES = True


def use(board):
    """Passe tout le script sur un écran : taille de la vitre, densité, polices, marges, touches."""
    global W, H, DPI, SPEC, F, M, GAP, SMALL, KEY, BAR, PICTURES
    b = BOARDS[board]
    W, H, DPI, PICTURES = b['W'], b['H'], b['dpi'], b['pictures']
    SPEC = {k: (FILES[k], s) for k, s in b['sizes'].items()}
    F = {k: ImageFont.truetype(os.path.join(FONTS, f), s) for k, (f, s) in SPEC.items()}
    M, GAP, SMALL = mm(b['margin']), mm(3), mm(2)   # marge, écart, petit écart
    KEY = mm(10)                                       # touche ronde minimale
    BAR = max(4, mm(1))                                # épaisseur de la barre de progression


use('4b')


def tone_icon(tone, normal=MUTED):
    return ACCENT if tone == 'on' else ALERT if tone == 'alert' else normal


class Glass:
    """Une vitre 480x480 noire, les primitives de l'écran, et la liste des zones pour la grille cotée."""

    def __init__(self):
        self.im = Image.new('RGB', (W, H), PAGE)
        self.d = ImageDraw.Draw(self.im)
        self.zones = []   # (nom, x, y, w, h, détail, tactile)

    def zone(self, name, x, y, w, h, detail='', tap=False):
        self.zones.append((name, int(x), int(y), int(w), int(h), detail, tap))

    def block(self, x, y, w, h, fill, r=0, name=None):
        self.d.rounded_rectangle([x, y, x + w - 1, y + h - 1], radius=r, fill=fill)
        if name:
            self.zone(name, x, y, w, h, 'bloc %s, rayon %d' % (ROLE[fill], r))

    def label(self, x, y, text, font, colour, w=None, align='left', name=None):
        """Un label LVGL : (x, y) le haut de sa ligne, `w` sa largeur ; trop long, coupé de points."""
        f = F[font]
        if w is not None and f.getlength(text) > w:
            while text and f.getlength(text + '…') > w:
                text = text[:-1]
            text = text.rstrip() + '…'
        tx = x
        if w is not None and align == 'center':
            tx = x + (w - f.getlength(text)) / 2
        elif w is not None and align == 'right':
            tx = x + w - f.getlength(text)
        self.d.text((tx, y), text, font=f, fill=colour, anchor='la')
        if name:
            self.zone(name, x, y, w if w is not None else f.getlength(text), lh(font),
                      '%s %s, %s' % (font, ROLE[colour], {'left': 'gauche', 'center': 'centré',
                                                           'right': 'droite'}[align]))

    def icon(self, cx, cy, icon, font, colour, name=None):
        self.d.text((cx, cy), chr(ICONS[icon]), font=F[font], fill=colour, anchor='mm')
        if name:
            s = lh(font)
            self.zone(name, cx - s // 2, cy - s // 2, s, s, '%s %s' % (font, ROLE[colour]))

    def key(self, x, y, size, icon, main=False, name=None):
        """Une touche ronde : RAISED et icône INK, ou ACCENT et icône ON_ACCENT pour lecture/pause."""
        self.d.ellipse([x, y, x + size - 1, y + size - 1], fill=ACCENT if main else RAISED)
        self.icon(x + size // 2, y + size // 2, icon, 'ICON', ON_ACCENT if main else INK)
        self.zone(name or 'touche ' + icon, x, y, size, size,
                  'rond %s, ICON %s ; %.1f mm' % ('ACCENT' if main else 'RAISED', 'ON_ACCENT' if main else 'INK',
                                                  size * 25.4 / DPI), tap=True)

    def cover(self, x, y, side, r, name='pochette'):
        pic = Image.open(COVER).convert('RGB').resize((side, side), Image.LANCZOS)
        mask = Image.new('L', (side, side), 0)
        ImageDraw.Draw(mask).rounded_rectangle([0, 0, side - 1, side - 1], radius=r, fill=255)
        self.im.paste(pic, (x, y), mask)
        self.zone(name, x, y, side, side, 'ui::picture, rayon %d' % r)

    def save(self, name):
        self.im.save(os.path.join(OUT, name + '.png'))
        return self


def fit(text, width, fonts):
    """La plus grande police de `fonts` où `text` tient dans `width`, sinon la dernière."""
    for f in fonts:
        if tw(text, f) <= width:
            return f
    return fonts[-1]


# ---- Parties communes ------------------------------------------------------------------------------------------------
def header(g, y=None):
    y = M if y is None else y
    """L'heure en DIGITS à gauche, le jour et la date sur deux lignes à droite."""
    g.label(M, y, TIME, 'DIGITS', INK, name='heure')
    two = 2 * lh('BODY_LARGE')
    top = y + (lh('DIGITS') - two) // 2 + mm(1)
    g.label(M, top, WEEKDAY, 'BODY_LARGE', INK, w=W - 2 * M, align='right', name='jour')
    g.label(M, top + lh('BODY_LARGE'), DAY, 'BODY_LARGE', MUTED, w=W - 2 * M, align='right', name='date')
    return y + lh('DIGITS')


def big_clock(g, y=None):
    y = M - mm(2) if y is None else y
    """L'heure en DIGITS_LARGE centrée et la date dessous : la page sans musique."""
    g.label(M, y, TIME, 'DIGITS_LARGE', INK, w=W - 2 * M, align='center', name='heure')
    y += lh('DIGITS_LARGE') - round(0.12 * SPEC['DIGITS_LARGE'][1])   # sous la ligne de base des chiffres
    g.label(M, y, DATE, 'BODY_LARGE', MUTED, w=W - 2 * M, align='center', name='date')
    return y + lh('BODY_LARGE')


def chip(g, x, y, w, h, e, i, card=True, big=False):
    """Une entité : pastille d'icône, valeur, nom. `big` : valeur en VALUE/HEADLINE, sinon HEADLINE/TITLE."""
    label, value, icon, tone = e
    if card:
        g.block(x, y, w, h, CARD, r=SMALL)
    pad = SMALL
    vcol = ALERT if tone == 'alert' else INK
    if w < mm(24):
        stack = lh('ICON_SMALL') + lh('HEADLINE') + lh('BODY')
        if h >= stack + 2 * mm(1.5):
            # Cellule étroite et haute : icône, valeur, nom empilés et centrés.
            vf = fit(value, w - 2 * mm(1), ['VALUE', 'HEADLINE', 'TITLE'] if big and
                     h >= stack - lh('HEADLINE') + lh('VALUE') + 2 * mm(1.5) else ['HEADLINE', 'TITLE'])
            top = y + (h - (stack - lh('HEADLINE') + lh(vf))) // 2
            g.icon(x + w // 2, top + lh('ICON_SMALL') // 2, icon, 'ICON_SMALL', tone_icon(tone))
            g.label(x + mm(1), top + lh('ICON_SMALL'), value, vf, vcol, w=w - 2 * mm(1), align='center')
            g.label(x + mm(1), top + lh('ICON_SMALL') + lh(vf), label, 'BODY', MUTED, w=w - 2 * mm(1),
                    align='center')
            g.zone('entité %d' % (i + 1), x, y, w, h, 'empilée : ICON_SMALL, %s, BODY, centrés' % vf)
        else:
            # Cellule étroite et basse : icône sans pastille, valeur et nom à droite.
            p, s = mm(1.2), lh('ICON_SMALL')
            g.icon(x + p + s // 2, y + h // 2, icon, 'ICON_SMALL', tone_icon(tone))
            tx = x + p + s + mm(1)
            top = y + (h - lh('TITLE') - lh('BODY')) // 2
            g.label(tx, top, value, 'TITLE', vcol, w=x + w - p - tx)
            g.label(tx, top + lh('TITLE'), label, 'BODY', MUTED, w=x + w - p - tx)
            g.zone('entité %d' % (i + 1), x, y, w, h, 'compacte : ICON_SMALL, TITLE, BODY')
        return
    g.zone('entité %d' % (i + 1), x, y, w, h, 'bloc CARD, rayon %d, pastille' % SMALL if card else 'sans fond')
    disc = min(h - 2 * pad, mm(8) if big else mm(6.5))
    cx, cy = x + pad + disc // 2, y + h // 2
    g.d.ellipse([cx - disc // 2, cy - disc // 2, cx + disc // 2 - 1, cy + disc // 2 - 1],
                fill=ACCENT_TINT if tone == 'on' else TRACK)
    g.icon(cx, cy, icon, 'ICON_SMALL', tone_icon(tone, INK))
    tx = x + pad + disc + SMALL
    w_ = x + w - pad - tx
    fonts = ['VALUE', 'HEADLINE'] if big and h - 2 * pad >= lh('VALUE') + lh('BODY') else ['HEADLINE', 'TITLE']
    # Une valeur et son nom tiennent dans la hauteur de la tuile : sinon une police plus petite (TITLE au moins).
    fonts = [f for f in fonts if lh(f) + lh('BODY') <= h - 2] or ['TITLE']
    vf = fit(value, w_, fonts)
    nf = 'BODY_LARGE' if big and vf == 'VALUE' else 'BODY'
    top = y + (h - lh(vf) - lh(nf)) // 2
    g.label(tx, top, value, vf, ALERT if tone == 'alert' else INK, w=w_)
    g.label(tx, top + lh(vf), label, nf, MUTED, w=w_)


def grid(g, items, x, y, w, h, cols, gap=None, big=False, card=True):
    gap = SMALL if gap is None else gap
    rows = (len(items) + cols - 1) // cols
    cw, ch = (w - (cols - 1) * gap) // cols, (h - (rows - 1) * gap) // rows
    for i, e in enumerate(items):
        col, row = i % cols, i // cols
        in_row = len(items) - row * cols if row == rows - 1 else cols
        off = (cols - in_row) * (cw + gap) // 2
        chip(g, x + off + col * (cw + gap), y + row * (ch + gap), cw, ch, e, i, card=card, big=big)
    return cw, ch


def progress(g, x, y, w, t, times='under'):
    """La barre (TRACK, remplissage ACCENT) et les durées : dessous, ou de part et d'autre ('sides')."""
    elapsed, total = '%d:%02d' % divmod(t['pos'], 60), '%d:%02d' % divmod(t['dur'], 60)
    if times == 'sides':
        tw_ = int(tw('00:00', 'BODY')) + SMALL
        g.label(x, y, elapsed, 'BODY', MUTED, w=tw_ - SMALL, align='right', name='écoulé')
        g.label(x + w - tw_ + SMALL, y, total, 'BODY', MUTED, name='durée')
        by = y + (lh('BODY') - BAR) // 2
        bx, bw = x + tw_, w - 2 * tw_
    else:
        bx, by, bw = x, y, w
    g.block(bx, by, bw, BAR, TRACK, r=BAR // 2)
    g.block(bx, by, max(1, round(bw * t['pos'] / t['dur'])), BAR, ACCENT, r=BAR // 2)
    g.zone('progression', bx, by, bw, BAR, 'bloc TRACK, remplissage ACCENT, %d px' % BAR)
    if times == 'under':
        ty = y + BAR + mm(1)
        g.label(x, ty, elapsed, 'BODY', MUTED, name='écoulé')
        g.label(x, ty, total, 'BODY', MUTED, w=w, align='right', name='durée')
        return BAR + mm(1) + lh('BODY')
    return lh('BODY')


def keys(g, x, y, w, size, state, volume=False, gap=None):
    """Précédent, lecture/pause, suivant (et volume - et + aux bouts), centrés dans `w`."""
    names = ['skip-previous', 'pause' if state == 'playing' else 'play', 'skip-next']
    if volume:
        names = ['volume-minus'] + names + ['volume-plus']
    n = len(names)
    gap = gap if gap is not None else min(GAP, (w - n * size) // (n - 1))
    row = n * size + (n - 1) * gap
    kx = x + (w - row) // 2
    for i, icon in enumerate(names):
        g.key(kx + i * (size + gap), y, size, icon, main=icon in ('play', 'pause'),
              name='touche ' + {'skip-previous': 'précédent', 'skip-next': 'suivant', 'play': 'lecture',
                                'pause': 'pause', 'volume-minus': 'volume -', 'volume-plus': 'volume +'}[icon])


def badge(g, x, y, w, state, clock=False):
    """Logo Spotify (GOOD) et « Spotify », ou « En pause » ; l'heure à droite si demandée."""
    s = lh('ICON_SMALL')
    g.icon(x + s // 2, y + lh('BODY') // 2, 'spotify', 'ICON_SMALL', GOOD, name='logo Spotify')
    g.label(x + s + mm(1), y, 'Spotify' if state == 'playing' else 'Spotify · En pause', 'BODY', MUTED,
            w=w - s - mm(1), name='badge')


# =====================================================================================================================
# Piste A · Bandeau : en-tête, entités compactes, bandeau Spotify en carte en bas
# =====================================================================================================================
def piste_a(state):
    g = Glass()
    aw = W - 2 * M
    if state is None:
        y = big_clock(g) + GAP
        grid(g, ENT, M, y, aw, H - M - y, 3 if len(ENT) > 4 else 2, big=False)
        return g
    y = header(g) + SMALL
    pad = SMALL
    cover = mm(10)
    row1 = cover
    band_h = pad + row1 + SMALL + lh('BODY') + SMALL + KEY + pad
    by = H - M - band_h
    # Les entités : de 3 à 6, en 3 colonnes de cartes compactes, entre l'en-tête et le bandeau.
    grid(g, ENT, M, y, aw, by - SMALL - y, 3)
    g.block(M, by, aw, band_h, CARD, r=GAP, name='bandeau')
    g.cover(M + pad, by + pad, cover, mm(1.5))
    tx = M + pad + cover + SMALL
    tw_ = aw - 2 * pad - cover - SMALL
    badge(g, tx, by + pad - mm(0.5), tw_, state)
    g.label(tx, by + pad + lh('BODY') - mm(0.5), SONG['title'] + ' · ' + SONG['artist'], 'TITLE', INK, w=tw_,
            name='titre · artiste')
    py = by + pad + row1 + SMALL
    progress(g, M + pad, py, aw - 2 * pad, SONG, times='sides')
    keys(g, M + pad, py + lh('BODY') + SMALL, aw - 2 * pad, KEY, state, volume=True)
    return g


# =====================================================================================================================
# Piste B · Deux colonnes : la musique à gauche (grande pochette, touches dessous), l'heure et la liste à droite
# =====================================================================================================================
def piste_b(state):
    g = Glass()
    aw = W - 2 * M
    if state is None:
        y = header(g) + GAP
        rows(g, ENT, M, y, aw, H - M - y, two_lines=False)
        return g
    left = 3 * KEY + 2 * mm(1)       # trois touches côte à côte : la largeur de la colonne musique
    cover = left
    y = M
    g.cover(M, y, cover, mm(2))
    y += cover + SMALL
    g.label(M, y, SONG['title'], 'HEADLINE', INK, w=left, name='titre')
    y += lh('HEADLINE')
    g.label(M, y, SONG['artist'] if state == 'playing' else 'En pause · ' + SONG['artist'], 'BODY_LARGE', MUTED,
            w=left, name='artiste')
    y += lh('BODY_LARGE') + SMALL
    y += progress(g, M, y, left, SONG) + SMALL
    keys(g, M, H - M - KEY, left, KEY, state, gap=mm(1))
    # La colonne de droite : l'heure, la date, une ligne par entité.
    rx, rw = M + left + GAP, aw - left - GAP
    g.icon(rx + rw - lh('ICON_SMALL') // 2, M + lh('ICON_SMALL') // 2, 'spotify', 'ICON_SMALL', GOOD,
           name='logo Spotify')
    g.label(rx, M + lh('ICON_SMALL') - mm(1), TIME, 'DIGITS', INK, name='heure')
    y = M + lh('ICON_SMALL') - mm(1) + lh('DIGITS') - mm(1)
    g.label(rx, y, DAY, 'BODY_LARGE', MUTED, w=rw, name='date')
    y += lh('BODY_LARGE') + GAP
    rows(g, ENT, rx, y, rw, H - M - y, two_lines=True)
    return g


def rows(g, items, x, y, w, h, two_lines):
    """Une ligne par entité, filets LINE entre elles : icône, puis nom et valeur (sur deux lignes ou de part et d'autre)."""
    n = len(items)
    rh = min(h // n, mm(10))
    y += (h - n * rh) // 2
    s = lh('ICON_SMALL')
    for i, (label, value, icon, tone) in enumerate(items):
        yy = y + i * rh
        if i:
            g.block(x + s + SMALL, yy, w - s - SMALL, 1, LINE)
        g.zone('entité %d' % (i + 1), x, yy, w, rh, 'ligne, filet LINE au-dessus')
        cy = yy + rh // 2
        g.icon(x + s // 2, cy, icon, 'ICON_SMALL', tone_icon(tone))
        tx, w_ = x + s + SMALL, w - s - SMALL
        if two_lines:
            top = cy - (lh('TITLE') + lh('BODY')) // 2
            g.label(tx, top, value, 'TITLE', INK, w=w_)
            g.label(tx, top + lh('TITLE'), label, 'BODY', MUTED, w=w_)
        else:
            vf = 'HEADLINE' if rh >= lh('HEADLINE') + mm(1) else 'TITLE'
            g.label(x, cy - lh(vf) // 2, value, vf, INK, w=w, align='right')
            g.label(tx, cy - lh('BODY_LARGE') // 2, label, 'BODY_LARGE', MUTED, w=w_ - tw(value, vf) - SMALL)


# =====================================================================================================================
# Piste C · Mosaïque : tout en cartes sur une grille de 3 colonnes ; la carte musique occupe le rang du bas
# =====================================================================================================================
def piste_c(state):
    g = Glass()
    aw = W - 2 * M
    cw = (aw - 2 * SMALL) // 3
    # Rang 1 : la carte de l'heure (2 colonnes) et la météo (1 colonne).
    r1 = mm(17)
    g.block(M, M, 2 * cw + SMALL, r1, CARD, r=GAP, name="carte de l'heure")
    g.label(M + GAP, M + mm(1.5), TIME, 'DIGITS', INK, name='heure')
    g.label(M + GAP, M + mm(1.5) + lh('DIGITS') - mm(1.5), DATE, 'BODY', MUTED, name='date')
    wx = M + 2 * (cw + SMALL)
    label, value, icon, tone = ENT[0]
    g.block(wx, M, cw, r1, CARD, r=GAP, name='carte météo')
    g.icon(wx + cw // 2, M + mm(1.5) + lh('ICON') // 2, icon, 'ICON', INK, name='icône météo')
    g.label(wx, M + mm(1.5) + lh('ICON'), value, 'HEADLINE', INK, w=cw, align='center', name='température')
    g.label(wx, M + mm(1.5) + lh('ICON') + lh('HEADLINE') - mm(0.5), label, 'BODY', MUTED, w=cw, align='center',
            name='état météo')
    y = M + r1 + SMALL
    rest = ENT[1:]
    if state is None:
        # Sans musique : les autres entités en grandes cartes sur tout le reste.
        grid(g, rest, M, y, aw, H - M - y, 3 if len(rest) > 4 else 2, big=True)
        return g
    pad = SMALL
    music_h = pad + lh('TITLE') + lh('BODY') + SMALL + BAR + SMALL + KEY + pad
    my = H - M - music_h
    # Avec musique : 3 entités sur un rang (les suivantes attendent la fin de la musique).
    grid(g, rest[:3], M, y, aw, my - SMALL - y, 3)
    g.block(M, my, aw, music_h, CARD, r=GAP, name='carte musique')
    cover = music_h - 2 * pad
    g.cover(M + pad, my + pad, cover, mm(1.5))
    tx = M + pad + cover + GAP
    tw_ = aw - 2 * pad - cover - GAP
    s = lh('ICON_SMALL')
    g.icon(tx + tw_ - s // 2, my + pad + lh('TITLE') // 2, 'spotify', 'ICON_SMALL', GOOD, name='logo Spotify')
    g.label(tx, my + pad, SONG['title'], 'TITLE', INK, w=tw_ - s - mm(1), name='titre')
    g.label(tx, my + pad + lh('TITLE'), SONG['artist'] if state == 'playing' else 'En pause · ' + SONG['artist'],
            'BODY', MUTED, w=tw_, name='artiste')
    py = my + pad + lh('TITLE') + lh('BODY') + SMALL
    g.block(tx, py, tw_, BAR, TRACK, r=BAR // 2)
    g.block(tx, py, round(tw_ * SONG['pos'] / SONG['dur']), BAR, ACCENT, r=BAR // 2)
    g.zone('progression', tx, py, tw_, BAR, 'bloc TRACK, remplissage ACCENT, %d px, sans durées' % BAR)
    keys(g, tx, py + BAR + SMALL, tw_, KEY, state)
    return g


# =====================================================================================================================
# Cotes et planches
# =====================================================================================================================
def annotate(g, title, k=2):
    """La maquette agrandie `k` fois, chaque zone tracée : magenta les zones, cyan les zones tactiles."""
    big = g.im.resize((W * k, H * k), Image.NEAREST).convert('RGB')
    d = ImageDraw.Draw(big, 'RGBA')
    small = ImageFont.truetype(os.path.join(FONTS, 'Roboto-500.ttf'), 13)
    for name, x, y, w, h, detail, tap in g.zones:
        c = (0, 220, 255, 255) if tap else (255, 0, 200, 200)
        d.rectangle([k * x, k * y, k * (x + w) - 1, k * (y + h) - 1], outline=c, width=2 if tap else 1)
        if tap or name.startswith(('entité', 'bandeau', 'carte', 'pochette', 'heure')):
            txt = '%s %dx%d @%d,%d' % (name, w, h, x, y)
            d.rectangle([k * x + 2, k * y + 2, k * x + 6 + small.getlength(txt), k * y + 19], fill=(0, 0, 0, 190))
            d.text((k * x + 4, k * y + 3), txt, font=small, fill=c)
    # La marge, où l'écran décale la page d'1 mm par minute.
    d.rectangle([k * M, k * M, k * (W - M) - 1, k * (H - M) - 1], outline=(255, 200, 0, 160), width=1)
    d.text((k * M, max(2, k * M - 18)), title + '  ·  marge %d px, écart %d / %d px, touche %d px' % (M, GAP, SMALL, KEY),
           font=small, fill=(255, 200, 0, 255))
    return big


def planche(cells, name, cols, scale=1.0):
    """Les images côte à côte (toutes de la même taille), mises à l'échelle `scale`, chacune avec sa légende."""
    cap_font = ImageFont.truetype(os.path.join(FONTS, 'Roboto-700.ttf'), 18)
    sub_font = ImageFont.truetype(os.path.join(FONTS, 'Roboto-400.ttf'), 16)
    pad, cap = 24, 56
    w, h = round(cells[0][0].width * scale), round(cells[0][0].height * scale)
    nrows = (len(cells) + cols - 1) // cols
    sheet = Image.new('RGB', (pad + cols * (w + pad), pad + nrows * (h + cap + pad)), (0x30, 0x30, 0x30))
    d = ImageDraw.Draw(sheet)
    for i, (im, title, sub) in enumerate(cells):
        x, y = pad + (i % cols) * (w + pad), pad + (i // cols) * (h + cap + pad)
        d.text((x, y), title, font=cap_font, fill=(0xF0, 0xF0, 0xF0))
        d.text((x, y + 24), sub, font=sub_font, fill=(0xB0, 0xB0, 0xB0))
        sheet.paste(im if scale == 1 else im.resize((w, h), Image.LANCZOS), (x, y + cap))
    sheet.save(os.path.join(OUT, name + '.png'))


PISTES = [
    ('a_bandeau', 'A · Bandeau', piste_a, 'entités compactes au milieu, carte Spotify en bas avec volume'),
    ('b_colonnes', 'B · Deux colonnes', piste_b, 'grande pochette et touches à gauche, heure et liste à droite'),
    ('c_mosaique', 'C · Mosaïque', piste_c, 'tout en cartes ; météo à part ; musique au rang du bas'),
]
STATE_TITLE = {'lecture': 'en lecture', 'pause': 'en pause', 'sans_musique': 'sans musique'}
# La piste retenue, sur la 4B seulement : (écran, fonction, préfixe des fichiers, échelle des planches, des cotes).
RETENUE = [('4b', piste_a, 'page_a_bandeau', 1, 2)]


def main():
    os.makedirs(OUT, exist_ok=True)
    # Les trois pistes sur la 4B : la planche qui a servi au choix.
    use('4b')
    compare = []
    for key, title, fn, sub in PISTES:
        for st, state in STATES:
            g = fn(state)
            if key != 'a_bandeau':
                g.save('page_%s_%s' % (key, st))
            compare.append((g.im, '%s · %s' % (title, STATE_TITLE[st]), sub))
    planche(compare, 'planche_page_unique', 3)
    # La piste retenue, A · Bandeau, avec ses cotes.
    md = ['# Grilles cotées de la piste A · Bandeau', '',
          'Généré par `maquettes.py`. Pixels de la vitre, origine en haut à gauche ; x, y le coin haut gauche, w x h la '
          'taille. Les tailles en mm passent par `ui::mm()` de l\'écran ; les polices sont les `tessera::Font` de '
          'l\'écran, à leur taille réelle.', '']
    for board, fn, prefix, scale, k in RETENUE:
        use(board)
        b = BOARDS[board]
        md += ['# %s (%dx%d, %s dpi)' % (b['name'], W, H, b['dpi']), '',
               '1 mm = %.2f px ; marge `ui::mm(%d)` = %d px, écart `ui::mm(3)` = %d px, petit écart `ui::mm(2)` = %d '
               'px, touche `ui::mm(10)` = %d px, barre %d px. Images : %s. Polices (taille / hauteur de ligne) : %s.' % (
                   DPI / 25.4, b['margin'], M, GAP, SMALL, KEY, BAR, 'oui' if PICTURES else 'non (pas de pochette)',
                   ', '.join('%s %d/%d' % (f, SPEC[f][1], lh(f)) for f in SPEC)), '']
        cells, cotes = [], []
        for st, state in STATES:
            g = fn(state).save('%s_%s' % (prefix, st))
            cells.append((g.im, 'A · Bandeau · %s' % STATE_TITLE[st], '%s, %dx%d' % (b['name'], W, H)
                          + ('' if scale == 1 else ' (affiché x%g)' % scale)))
            md += ['## %s · %s' % (b['name'], STATE_TITLE[st]), '', '| Zone | x | y | w | h | Détail |',
                   '|---|---:|---:|---:|---:|---|']
            md += ['| %s%s | %d | %d | %d | %d | %s |' % (n, ' (tactile)' if t else '', x, y, w, h, d)
                   for n, x, y, w, h, d, t in g.zones]
            md.append('')
            if state == 'playing':
                cotes.append((annotate(g, 'A · Bandeau', k), 'A · Bandeau · grille cotée (x%d)' % k,
                              '%s : magenta les zones, cyan les touches' % b['name']))
        planche(cells, 'planche_bandeau_%s' % board, 3, scale)
        planche(cotes, 'cotes_bandeau_%s' % board, 1)
    with open(os.path.join(OUT, 'cotes.md'), 'w') as f:
        f.write('\n'.join(md) + '\n')


if __name__ == '__main__':
    main()
