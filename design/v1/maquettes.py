"""Maquettes 480x480 des deux écrans de veille du plugin « veille » (design/v1).

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

<dossier_polices_tessera> est le dossier `fonts/` du dépôt Tessera (MaxGramser/homeassistant_espscreen) : Roboto 400,
500 et 700 et materialdesignicons-webfont.ttf, les polices que l'écran embarque. Sortie par défaut : le dossier du
script.

Tout est dessiné avec les valeurs réelles de l'écran Waveshare ESP32-S3-Touch-LCD-4B (look « standard », 170 dpi,
LOOK_SCALE 1) : tailles des polices de packages/looks/standard.yaml, couleurs sombres des rôles de theme.h, marge
ui::mm(5), écart ui::mm(3), touches de 10 à 11 mm. Les maquettes « actuel_* » reproduisent la mise en page de
veille_v1/components/veille/veille.cpp telle que le code la calcule.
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
    'thermometer': 0xF050F, 'water-percent': 0xF058E, 'door-closed': 0xF081B, 'lightbulb': 0xF0335,
    'flash': 0xF0241, 'weather-cloudy': 0xF0590, 'window-open': 0xF05B1, 'smoke-detector': 0xF0392,
    'garage': 0xF06D9, 'shield-off': 0xF099E, 'home-account': 0xF0826, 'spotify': 0xF04C7, 'music': 0xF075A,
    'play': 0xF040A, 'pause': 0xF03E4, 'skip-next': 0xF04AD, 'skip-previous': 0xF04AE, 'volume-plus': 0xF075D,
    'volume-minus': 0xF075E,
}

# ---- Données d'exemple (veille_v1/preview.yaml) ----------------------------------------------------------------------
TIME, DATE, WEEKDAY, DAY = '21:47', 'Dimanche 6 décembre', 'Dimanche', '6 décembre'
SIX = [('Salon', '21,5 °C', 'thermometer', ''), ('Humidité', '54 %', 'water-percent', ''),
       ("Porte d'entrée", 'Fermée', 'door-closed', ''), ('Lumière cuisine', 'Allumé', 'lightbulb', 'on'),
       ('Consommation', '1043 W', 'flash', ''), ('Météo', 'Nuageux, 12°', 'weather-cloudy', '')]
EIGHT = [('Salon', '21,5 °C', 'thermometer', ''), ('Chambre', '19 °C', 'thermometer', ''),
         ('Fenêtre bureau', 'Ouverte', 'window-open', 'on'), ('Détecteur fumée', 'Détecté', 'smoke-detector', 'alert'),
         ('Garage', 'Fermé', 'garage', ''), ('Alarme', 'Désactivée', 'shield-off', ''),
         ('Maxime', 'Domicile', 'home-account', 'on'), ('Spotify', 'Evening Drive', 'spotify', 'on')]
TRACK_INFO = dict(name='Spotify', title='Evening Drive', artist='Nova Coast', album='Coastlines',
                  pos=81, dur=214, playing=True)


def tone_icon(tone, normal=MUTED):
    return ACCENT if tone == 'on' else ALERT if tone == 'alert' else normal


def tone_value(tone):
    return ALERT if tone == 'alert' else INK


class Glass:
    """Une vitre 480x480 noire et les primitives de l'écran : label, bloc, icône, image."""

    def __init__(self):
        self.im = Image.new('RGB', (W, H), PAGE)
        self.d = ImageDraw.Draw(self.im)

    def block(self, x, y, w, h, fill, r=0):
        self.d.rounded_rectangle([x, y, x + w - 1, y + h - 1], radius=r, fill=fill)

    def circle(self, cx, cy, r, fill):
        self.d.ellipse([cx - r, cy - r, cx + r - 1, cy + r - 1], fill=fill)

    def label(self, x, y, text, font, colour, w=None, align='left', cut='dots'):
        """Un label LVGL : (x, y) le haut de sa ligne ; `w` sa largeur ; trop long, coupé de points ou net (clip)."""
        f = F[font]
        if w is not None and f.getlength(text) > w:
            if cut == 'dots':
                while text and f.getlength(text + '…') > w:
                    text = text[:-1]
                text = text.rstrip() + '…'
            else:  # LV_LABEL_LONG_CLIP : coupé net au bord
                layer = Image.new('RGB', (int(w), lh(font)), PAGE)
                ImageDraw.Draw(layer).text((0, 0), text, font=f, fill=colour, anchor='la')
                mask = Image.new('L', layer.size, 0)
                ImageDraw.Draw(mask).text((0, 0), text, font=f, fill=255, anchor='la')
                self.im.paste(layer, (int(x), int(y)), mask)
                return
        tx = x
        if w is not None and align == 'center':
            tx = x + (w - f.getlength(text)) / 2
        elif w is not None and align == 'right':
            tx = x + w - f.getlength(text)
        self.d.text((tx, y), text, font=f, fill=colour, anchor='la')

    def text_lines(self, x, y, text, font, colour, w, lines, align='left'):
        """Un ui::text : retour à la ligne sur `lines` lignes au plus, la dernière coupée de points."""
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
        for i, row in enumerate(rows):
            self.label(x, y + i * lh(font), row, font, colour, w=w, align=align)
        return len(rows)

    def icon(self, cx, cy, name, font, colour):
        self.d.text((cx, cy), chr(ICONS[name]), font=F[font], fill=colour, anchor='mm')

    def cover(self, x, y, side, r):
        pic = Image.open(COVER).convert('RGB').resize((side, side), Image.LANCZOS)
        mask = Image.new('L', (side, side), 0)
        ImageDraw.Draw(mask).rounded_rectangle([0, 0, side - 1, side - 1], radius=r, fill=255)
        self.im.paste(pic, (x, y), mask)

    def save(self, name):
        self.im.save(os.path.join(OUT, name + '.png'))
        return self.im


M, GAP = mm(5), mm(3)


def fit(text, width, fonts):
    """La plus grande police de `fonts` où `text` tient dans `width`, sinon la dernière."""
    for f in fonts:
        if tw(text, f) <= width:
            return f
    return fonts[-1]


# =====================================================================================================================
# État actuel : la mise en page de veille.cpp (PanelSaver::show/layout, SpotifySaver::show), recalculée
# =====================================================================================================================
def actuel_entites(items):
    g = Glass()
    y = M
    g.label(M, y, TIME, 'DIGITS', INK)
    y += lh('DIGITS')
    g.label(M, y, DATE, 'BODY_LARGE', MUTED)
    y += lh('BODY_LARGE') + GAP
    ax, ay, aw, ah = M, y, W - 2 * M, max(mm(10), H - y - M)
    n = len(items)
    cols = 2 if n <= 4 else 3  # columns_for, vitre carrée
    rows = (n + cols - 1) // cols
    cw, ch = (aw - (cols - 1) * GAP) // cols, (ah - (rows - 1) * GAP) // rows
    pad = max(mm(2), min(cw, ch) // 12)
    icon_h, name_h, inner = lh('ICON'), lh('BODY'), ch - 2 * pad
    stacked = inner >= icon_h + lh('VALUE') + name_h
    vf = 'VALUE'
    if not stacked:
        vf = 'VALUE' if inner >= lh('VALUE') + name_h else 'HEADLINE'
        if inner < lh(vf) + name_h:
            vf = 'TITLE'
    for i, (name, value, icon, tone) in enumerate(items):
        col, row = i % cols, i // cols
        in_row = n - row * cols if row == rows - 1 else cols
        off = (cols - in_row) * (cw + GAP) // 2
        x, yy = ax + off + col * (cw + GAP), ay + row * (ch + GAP)
        g.block(x, yy, cw, ch, CARD, r=mm(3))
        if stacked:
            g.icon(x + pad + icon_h // 2, yy + pad + icon_h // 2, icon, 'ICON', tone_icon(tone))
            ny = yy + ch - pad - name_h
            g.label(x + pad, ny, name, 'BODY', MUTED, w=cw - 2 * pad, cut='clip')
            g.label(x + pad, ny - lh(vf), value, vf, tone_value(tone), w=cw - 2 * pad, cut='clip')
        else:
            text_w = max(1, cw - 3 * pad - icon_h)
            top = (ch - lh(vf) - name_h) // 2
            g.icon(x + cw - pad - icon_h // 2, yy + ch // 2, icon, 'ICON', tone_icon(tone))
            g.label(x + pad, yy + top, value, vf, tone_value(tone), w=text_w, cut='clip')
            g.label(x + pad, yy + top + lh(vf), name, 'BODY', MUTED, w=text_w, cut='clip')
    return g.save('actuel_entites')


def keys_row(g, x, y, w, size, gap, playing=True, centre=True):
    """Les cinq touches rondes : volume -, précédent, lecture/pause (accent), suivant, volume +."""
    names = ['volume-minus', 'skip-previous', 'pause' if playing else 'play', 'skip-next', 'volume-plus']
    row = 5 * size + 4 * gap
    kx = x + (w - row) // 2 if centre else x
    for i, n in enumerate(names):
        cx = kx + i * (size + gap) + size // 2
        g.circle(cx, y + size // 2, size // 2, ACCENT if i == 2 else RAISED)
        g.icon(cx, y + size // 2, n, 'ICON', ON_ACCENT if i == 2 else INK)


def fit_keys(width):
    size, gap = mm(11), GAP
    if 5 * size + 4 * gap > width:
        size, gap = mm(10), mm(2)
    return size, gap


def progress(g, x, y, w, t, bar_h=None, times=True):
    bar_h = bar_h or max(4, mm(1))
    g.block(x, y, w, bar_h, TRACK, r=bar_h // 2)
    g.block(x, y, max(1, round(w * t['pos'] / t['dur'])), bar_h, ACCENT, r=bar_h // 2)
    if times:
        ty = y + bar_h + mm(1)
        g.label(x, ty, '%d:%02d' % divmod(t['pos'], 60), 'BODY', MUTED)
        g.label(x, ty, '%d:%02d' % divmod(t['dur'], 60), 'BODY', MUTED, w=w, align='right')
        return bar_h + mm(1) + lh('BODY')
    return bar_h


def actuel_spotify(t):
    g = Glass()
    badge_h, title_h, artist_h, album_h = lh('BODY_LARGE'), lh('HEADLINE'), lh('BODY_LARGE'), lh('BODY')
    bar_h = max(4, mm(1))
    progress_h = bar_h + mm(1) + lh('BODY') + GAP
    col_x, col_w = M, W - 2 * M
    key, kgap = fit_keys(col_w)
    block = badge_h + GAP // 2 + title_h + artist_h + album_h + GAP + progress_h + key
    col_y = H - M - block
    side = max(0, min(col_y - GAP - M, col_w))
    g.cover((W - side) // 2, M + max(0, (col_y - GAP - M - side) // 2), side, mm(2))
    y = col_y
    iw = lh('ICON_SMALL')
    g.icon(col_x + iw // 2, y + badge_h // 2, 'spotify', 'ICON_SMALL', GOOD)
    clock_w = col_w // 3
    g.label(col_x + iw + mm(2), y, t['name'], 'BODY_LARGE', MUTED, w=col_w - iw - mm(2) - clock_w)
    g.label(col_x + col_w - clock_w, y, TIME, 'BODY_LARGE', MUTED, w=clock_w, align='right')
    y += badge_h + GAP // 2
    g.text_lines(col_x, y, t['title'], 'HEADLINE', INK, col_w, 1, align='center')
    y += title_h
    g.label(col_x, y, t['artist'], 'BODY_LARGE', MUTED, w=col_w, align='center')
    y += artist_h
    g.label(col_x, y, t['album'], 'BODY', SUBTLE, w=col_w, align='center')
    y += album_h + GAP
    progress(g, col_x, y, col_w, t)
    y += progress_h
    keys_row(g, col_x, y, col_w, key, kgap, t['playing'])
    return g.save('actuel_spotify')


# =====================================================================================================================
# Veille : entités, trois pistes
# =====================================================================================================================
def header_split(g):
    """L'heure en DIGITS à gauche, le jour et la date sur deux lignes à droite, alignés sur les chiffres."""
    g.label(M, M, TIME, 'DIGITS', INK)
    dh = lh('DIGITS')
    two = lh('BODY_LARGE') * 2
    top = M + (dh - two) // 2 + mm(1)
    g.label(M, top, WEEKDAY, 'BODY_LARGE', INK, w=W - 2 * M, align='right')
    g.label(M, top + lh('BODY_LARGE'), DAY, 'BODY_LARGE', MUTED, w=W - 2 * M, align='right')
    return M + dh + GAP


def entites_a(items, name):
    """A, « Cartes » : deux colonnes de cartes larges, l'icône dans une pastille, la valeur en grand."""
    g = Glass()
    y = header_split(g)
    n = len(items)
    cols = 2 if n > 1 else 1
    rows = (n + cols - 1) // cols
    aw, ah = W - 2 * M, H - y - M
    gap = mm(2)
    cw, ch = (aw - (cols - 1) * gap) // cols, min((ah - (rows - 1) * gap) // rows, mm(20))
    y += (ah - rows * ch - (rows - 1) * gap) // 2
    pad = mm(2)
    disc = min(ch - 2 * pad, mm(8))
    for i, (label, value, icon, tone) in enumerate(items):
        col, row = i % cols, i // cols
        in_row = n - row * cols if row == rows - 1 else cols
        off = (cols - in_row) * (cw + gap) // 2
        x, yy = M + off + col * (cw + gap), y + row * (ch + gap)
        g.block(x, yy, cw, ch, CARD, r=mm(2))
        cx, cy = x + pad + disc // 2, yy + ch // 2
        g.circle(cx, cy, disc // 2, ACCENT_TINT if tone == 'on' else (0x3A, 0x14, 0x12) if tone == 'alert' else TRACK)
        g.icon(cx, cy, icon, 'ICON_SMALL', tone_icon(tone, INK))
        tx = x + pad + disc + mm(2)
        tw_ = x + cw - pad - tx
        vf = fit(value, tw_, ['VALUE', 'HEADLINE', 'TITLE'] if ch - 2 * pad >= lh('VALUE') + lh('BODY') else
                 ['HEADLINE', 'TITLE'])
        top = yy + (ch - lh(vf) - lh('BODY')) // 2
        g.label(tx, top, value, vf, tone_value(tone), w=tw_)
        g.label(tx, top + lh(vf), label, 'BODY', MUTED, w=tw_)
    return g.save(name)


def entites_b(items, name):
    """B, « Horloge » : la grande heure au centre, la date dessous, les entités sans cartes, séparées par des filets."""
    g = Glass()
    y = M - mm(2)
    g.label(M, y, TIME, 'DIGITS_LARGE', INK, w=W - 2 * M, align='center')
    y += lh('DIGITS_LARGE') - mm(3)
    g.label(M, y, DATE, 'BODY_LARGE', MUTED, w=W - 2 * M, align='center')
    y += lh('BODY_LARGE') + GAP + mm(1)
    n = len(items)
    cols = n if n <= 3 else (2 if n == 4 else (3 if n <= 6 else 4))
    rows = (n + cols - 1) // cols
    aw, ah = W - 2 * M, H - y - M
    cw = aw // cols
    ch = (ah - (rows - 1) * mm(2)) // rows
    for r in range(rows):
        if r:
            g.block(M + mm(4), y + r * (ch + mm(2)) - mm(1) - 1, aw - mm(8), 1, LINE)
    for i, (label, value, icon, tone) in enumerate(items):
        col, row = i % cols, i // cols
        in_row = n - row * cols if row == rows - 1 else cols
        off = (cols - in_row) * cw // 2
        x, yy = M + off + col * cw, y + row * (ch + mm(2))
        if col:
            g.block(x, yy + mm(2), 1, ch - mm(4), LINE)
        inner = cw - mm(3)
        vf = fit(value, inner, ['HEADLINE', 'TITLE'])
        block_h = lh('ICON_SMALL') + lh(vf) + lh('BODY')
        top = yy + (ch - block_h) // 2
        g.icon(x + cw // 2, top + lh('ICON_SMALL') // 2, icon, 'ICON_SMALL', tone_icon(tone))
        g.label(x + mm(1.5), top + lh('ICON_SMALL'), value, vf, tone_value(tone), w=inner, align='center')
        g.label(x + mm(1.5), top + lh('ICON_SMALL') + lh(vf), label, 'BODY', SUBTLE, w=inner, align='center')
    return g.save(name)


def entites_c(items, name):
    """C, « Liste » : une ligne par entité, le nom à gauche, la valeur alignée à droite, des filets entre les lignes."""
    g = Glass()
    y = header_split(g)
    n = len(items)
    aw, ah = W - 2 * M, H - y - M
    rh = min(ah // n, mm(9))
    y += (ah - n * rh) // 2
    for i, (label, value, icon, tone) in enumerate(items):
        yy = y + i * rh
        if i:
            g.block(M + mm(8), yy, aw - mm(8), 1, LINE)
        cy = yy + rh // 2
        g.icon(M + mm(3), cy, icon, 'ICON_SMALL', tone_icon(tone))
        vw = tw(value, 'TITLE') if tw(value, 'TITLE') < aw * 0.5 else aw * 0.5
        g.label(M + mm(8), cy - lh('BODY_LARGE') // 2, label, 'BODY_LARGE', MUTED, w=aw - mm(8) - vw - mm(3))
        vf = 'HEADLINE' if tw(value, 'HEADLINE') <= aw * 0.5 and rh >= lh('HEADLINE') + mm(1) else 'TITLE'
        g.label(M, cy - lh(vf) // 2, value, vf, tone_value(tone), w=aw, align='right')
        if tone == 'alert':
            g.block(M - mm(2), yy + mm(1.5), mm(0.8), rh - mm(3), ALERT, r=2)
    return g.save(name)


# =====================================================================================================================
# Veille : Spotify, trois pistes
# =====================================================================================================================
def badge(g, x, y, w, t, clock=True):
    """Le badge du lecteur : logo Spotify vert et son nom ; l'heure à droite de la même ligne."""
    h = lh('BODY_LARGE')
    iw = lh('ICON_SMALL')
    g.icon(x + iw // 2, y + h // 2, 'spotify', 'ICON_SMALL', GOOD)
    g.label(x + iw + mm(1.5), y, t['name'], 'BODY_LARGE', MUTED, w=w // 2)
    if clock:
        g.label(x, y, TIME, 'BODY_LARGE', MUTED, w=w, align='right')
    return h


def spotify_a(t):
    """A, « Pochette à gauche » : pochette et textes côte à côte, puis la barre et les touches sur toute la largeur."""
    g = Glass()
    aw = W - 2 * M
    key, kgap = fit_keys(aw)
    side = mm(32)
    bottom = progress_h = max(4, mm(1)) + mm(1) + lh('BODY')
    total = side + GAP + mm(1) + progress_h + GAP + mm(1) + key
    y0 = (H - total) // 2
    g.cover(M, y0, side, mm(2))
    cx, cw = M + side + mm(4), aw - side - mm(4)
    y = y0
    y += badge(g, cx, y, cw, t) + mm(2)
    n = g.text_lines(cx, y, t['title'], 'HEADLINE', INK, cw, 2)
    y += n * lh('HEADLINE') + mm(1)
    g.label(cx, y, t['artist'], 'BODY_LARGE', MUTED, w=cw)
    y += lh('BODY_LARGE')
    g.label(cx, y, t['album'], 'BODY', SUBTLE, w=cw)
    y = y0 + side + GAP + mm(1)
    progress(g, M, y, aw, t)
    y += progress_h + GAP + mm(1)
    keys_row(g, M, y, aw, key, kgap, t['playing'])
    return g.save('spotify_a_pochette_gauche')


def spotify_b(t):
    """B, « Centrée » : grande pochette au centre, titre et artiste centrés, la barre sans les durées sous les touches."""
    g = Glass()
    aw = W - 2 * M
    key, kgap = fit_keys(aw)
    y = M - mm(1)
    y += badge(g, M, y, aw, t) + mm(2)
    bar = max(4, mm(1))
    rest = lh('HEADLINE') + lh('BODY_LARGE') + mm(2) + bar + lh('BODY') + mm(2) + key
    side = H - M + mm(1) - y - mm(3) - rest
    g.cover((W - side) // 2, y, side, mm(2))
    y += side + mm(3)
    g.label(M, y, t['title'], 'HEADLINE', INK, w=aw, align='center')
    y += lh('HEADLINE')
    g.label(M, y, t['artist'] + '  ·  ' + t['album'], 'BODY_LARGE', MUTED, w=aw, align='center')
    y += lh('BODY_LARGE') + mm(2)
    # La barre à la largeur de la pochette, les durées de part et d'autre.
    bx, bw = (W - side) // 2, side
    g.label(M, y + bar // 2 - lh('BODY') // 2, '%d:%02d' % divmod(t['pos'], 60), 'BODY', MUTED,
            w=bx - M - mm(2), align='right')
    g.label(bx + bw + mm(2), y + bar // 2 - lh('BODY') // 2, '%d:%02d' % divmod(t['dur'], 60), 'BODY', MUTED)
    progress(g, bx, y, bw, t, times=False)
    y += bar + lh('BODY') // 2 + mm(2) + lh('BODY') // 2
    keys_row(g, M, y, aw, key, kgap, t['playing'])
    return g.save('spotify_b_centree')


def spotify_c(t):
    """C, « Horloge et lecture » : l'heure reste la vedette ; la lecture dans une carte, les touches en bas."""
    g = Glass()
    aw = W - 2 * M
    key, kgap = fit_keys(aw)
    y = header_split(g)
    pad = mm(2.5)
    side = mm(20)
    bar = max(4, mm(1))
    card_h = pad + side + mm(2.5) + bar + mm(1) + lh('BODY') + pad
    keys_y = H - M - key
    cy = y + (keys_y - GAP - y - card_h) // 2
    g.block(M, cy, aw, card_h, CARD, r=mm(3))
    g.cover(M + pad, cy + pad, side, mm(1.5))
    tx, tw_ = M + pad + side + mm(3), aw - 2 * pad - side - mm(3)
    yy = cy + pad + (side - lh('BODY') - lh('HEADLINE') - lh('BODY_LARGE')) // 2
    iw = lh('ICON_SMALL')
    g.icon(tx + iw // 2 - 3, yy + lh('BODY') // 2, 'spotify', 'ICON_SMALL', GOOD)
    g.label(tx + iw, yy, t['name'] + '  ·  ' + t['album'], 'BODY', SUBTLE, w=tw_ - iw)
    yy += lh('BODY')
    g.label(tx, yy, t['title'], 'HEADLINE', INK, w=tw_)
    yy += lh('HEADLINE')
    g.label(tx, yy, t['artist'], 'BODY_LARGE', MUTED, w=tw_)
    progress(g, M + pad, cy + pad + side + mm(2.5), aw - 2 * pad, t)
    keys_row(g, M, keys_y, aw, key, kgap, t['playing'])
    return g.save('spotify_c_horloge')


# =====================================================================================================================
# Planches
# =====================================================================================================================
def planche(cells, name, cols):
    """Les maquettes côte à côte, chacune avec sa légende, sur un fond gris pour voir le bord de la vitre."""
    pad, cap = 24, 56
    rows = (len(cells) + cols - 1) // cols
    sheet = Image.new('RGB', (pad + cols * (W + pad), pad + rows * (H + cap + pad)), (0x30, 0x30, 0x30))
    d = ImageDraw.Draw(sheet)
    for i, (im, title, sub) in enumerate(cells):
        x, y = pad + (i % cols) * (W + pad), pad + (i // cols) * (H + cap + pad)
        d.text((x, y), title, font=F['TITLE'], fill=(0xF0, 0xF0, 0xF0))
        d.text((x, y + 24), sub, font=F['BODY'], fill=(0xB0, 0xB0, 0xB0))
        sheet.paste(im, (x, y + cap))
    sheet.save(os.path.join(OUT, name + '.png'))


def main():
    os.makedirs(OUT, exist_ok=True)
    t = TRACK_INFO
    a1, a2 = actuel_entites(SIX), actuel_spotify(t)
    planche([(a1, 'Actuel : entités', '6 entités en 3x2 : cellules de 124 px, valeurs coupées net'),
             (a2, 'Actuel : Spotify', 'vitre carrée : pochette de 140 px (21 mm)')], 'planche_actuel', 2)
    ent = [(entites_a, 'entites_a_cartes', 'A · Cartes', 'deux colonnes, pastille d\'icône, valeur en grand'),
           (entites_b, 'entites_b_horloge', 'B · Horloge', 'grande heure, entités sans cartes (épuré)'),
           (entites_c, 'entites_c_liste', 'C · Liste', 'une ligne par entité, valeur à droite')]
    cells = []
    for fn, fname, title, sub in ent:
        cells.append((fn(SIX, fname + '_6'), title + ' (6 entités)', sub))
    for fn, fname, title, sub in ent:
        cells.append((fn(EIGHT, fname + '_8'), title + ' (8 entités, une alerte)', sub))
    planche(cells, 'planche_entites', 3)
    planche([(spotify_a(t), 'A · Pochette à gauche', 'pochette 32 mm, titre sur deux lignes'),
             (spotify_b(t), 'B · Centrée', 'grande pochette, tout centré'),
             (spotify_c(t), 'C · Horloge et lecture', 'l\'heure en vedette, la lecture en carte')],
            'planche_spotify', 3)


if __name__ == '__main__':
    main()
