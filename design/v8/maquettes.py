"""design/v8 : Glance Minimal garde ses lignes ; la température, l'humidité et la luminosité y deviennent des lignes
à curseur, comme une barre de progression entre une valeur basse et une valeur haute, dont la couleur change avec la
valeur. Waveshare ESP32-S3-Touch-LCD-4B (480x480). Visuel seulement : rien n'engage le code.

Usage : python3 maquettes.py <dossier_polices_tessera> [dossier_sortie]

Ce que le code permet (vérifié) : la barre et le curseur sont des blocs ronds (ui::block, rayon = la moitié de la
hauteur) dont on calcule la largeur et la place à chaque valeur ; la couleur de la barre est un rôle du thème choisi
par la valeur, avec les six teintes que le plugin connaît déjà (bleu, vert, ambre, rouge, violet, blanc) et les mêmes
règles que les tuiles (« < 18 #bleu ; > 28 #rouge »). Un dégradé de plusieurs couleurs sur une barre n'existe pas
(LVGL du firmware : deux couleurs au plus, LV_USE_DRAW_SW_COMPLEX_GRADIENTS = 0) : la piste à zones juxtapose donc
des segments.
"""
import importlib.util
import os
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
if len(sys.argv) == 2:
    sys.argv.append(HERE)
spec = importlib.util.spec_from_file_location('v7', os.path.join(HERE, '..', 'v7', 'maquettes.py'))
v7 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v7)
v6, v1 = v7.v6, v7.v1
Glass, lh, tw, F = v7.Glass, v7.lh, v7.tw, v7.F
W, H, M, GAP, SMALL, ONE = v7.W, v7.H, v7.M, v7.GAP, v7.SMALL, v7.ONE
INK, MUTED, SUBTLE, LINE, TRACK = v7.INK, v7.MUTED, v7.SUBTLE, v7.LINE, v7.TRACK
caps, draw_value, value_width, ascent = v7.caps, v7.draw_value, v7.value_width, v7.ascent
PAGE = v1.PAGE
OUT = sys.argv[2] if len(sys.argv) > 2 else HERE
v1.ICONS.update({'door-closed': 0xF081B, 'lightbulb': 0xF0335})

# Les teintes que le plugin connaît déjà (role_of de veille.cpp) : bleu = ACCENT, vert = MARK_GREEN, ambre = MARK_AMBER,
# rouge = le ton ALERT, violet = MARK_PURPLE.
HUE = {'bleu': (0x0A, 0x93, 0xD2), 'vert': (0x4C, 0xAF, 0x50), 'ambre': (0xFF, 0xC1, 0x07),
       'rouge': (0xF4, 0x43, 0x36), 'violet': (0x92, 0x6B, 0xC7)}

# Une grandeur : (nom, icône, bas, haut, unité, zones). Les zones : (jusqu'à, teinte), la dernière jusqu'au haut.
QUANTITIES = {
    'temp': ('Température', 'thermometer', 10, 30, '°C',
             [(18, 'bleu'), (24, 'vert'), (28, 'ambre'), (30, 'rouge')],
             '« < 18 #bleu ; < 24 #vert ; < 28 #ambre ; #rouge »'),
    'hum': ('Humidité', 'water-percent', 0, 100, '%',
            [(30, 'ambre'), (60, 'vert'), (70, 'ambre'), (100, 'rouge')],
            '« < 30 #ambre ; < 60 #vert ; < 70 #ambre ; #rouge »'),
    'lux': ('Luminosité', 'sun-wireless', 0, 1000, 'lx',
            [(30, 'violet'), (150, 'bleu'), (500, 'vert'), (800, 'ambre'), (1000, 'rouge')],
            '« < 30 #violet ; < 150 #bleu ; < 500 #vert ; < 800 #ambre ; #rouge »'),
}


def zone_of(q, v):
    for upto, hue in q[5]:
        if v < upto:
            return hue
    return q[5][-1][1]


def fmt(v, unit):
    s = ('%.1f' % v).replace('.', ',') if unit == '°C' and v != int(v) else '%d' % round(v)
    return s + ' ' + unit


# ---- La barre : piste, remplissage, curseur -----------------------------------------------------------------------
S = 4


def bar(g, x, cy, w, thick, frac, hue, style, q=None, ground=PAGE):
    """Une barre de `w` px centrée sur `cy`. style 'progress' : piste TRACK, remplissage d'une teinte jusqu'au curseur ;
    style 'zones' : la piste en segments de teinte (pâles, celui de la valeur à pleine teinte), le curseur dessus."""
    kr = thick + 3  # rayon du curseur
    pad = 3
    hh = 2 * kr + 2 * pad
    w = int(w)
    big = Image.new('RGB', ((w + 2 * pad) * S, hh * S), ground)
    d = ImageDraw.Draw(big)
    by0 = (hh - thick) * S / 2
    box = [pad * S, by0, (pad + w) * S - 1, by0 + thick * S - 1]
    r = thick * S / 2
    kx = pad + kr + frac * (w - 2 * kr)
    if style == 'progress':
        d.rounded_rectangle(box, radius=r, fill=TRACK)
        if frac > 0:
            d.rounded_rectangle([box[0], box[1], kx * S, box[3]], radius=r, fill=HUE[hue])
    else:
        mask = Image.new('L', big.size, 0)
        ImageDraw.Draw(mask).rounded_rectangle(box, radius=r, fill=255)
        zones = Image.new('RGB', big.size, TRACK)
        zd = ImageDraw.Draw(zones)
        lo, prev = q[2], q[2]
        for upto, zh in q[5]:
            x0 = pad * S + (prev - lo) / (q[3] - lo) * w * S
            x1 = pad * S + (upto - lo) / (q[3] - lo) * w * S
            on = zh == hue and prev <= q_value(q, frac) < upto + (1e-9 if upto == q[3] else 0)
            col = HUE[zh] if on else tuple(round(c * 0.42 + ground[i] * 0.58) for i, c in enumerate(HUE[zh]))
            zd.rectangle([x0, 0, x1, big.size[1]], fill=col)
            prev = upto
        big.paste(zones, (0, 0), mask)
    # Le curseur : un rond INK cerclé de noir pour se détacher de la barre.
    cyk = hh * S / 2
    d.ellipse([(kx - kr) * S - 2 * S, cyk - kr * S - 2 * S, (kx + kr) * S + 2 * S, cyk + kr * S + 2 * S], fill=ground)
    d.ellipse([(kx - kr) * S, cyk - kr * S, (kx + kr) * S, cyk + kr * S], fill=INK)
    g.im.paste(big.resize((w + 2 * pad, hh), Image.LANCZOS), (x - pad, round(cy - hh / 2)))


def q_value(q, frac):
    return q[2] + frac * (q[3] - q[2])


def caps_w(text):
    f = F['BODY']
    return sum(f.getlength(c) for c in text.upper()) + v6.TRACKING * (len(text) - 1)


# ---- La liste : des lignes de bandeau et des lignes à curseur -------------------------------------------------------
PLAIN = [('lightbulb', 'Allumée', 'Lampe salon', 'on'), ('door-closed', 'Fermée', "Porte d'entrée", '')]


def rows(g, x, y, w, h, readings, style, plain=PLAIN, layout='ligne'):
    """readings : [(clé de grandeur, valeur)]. layout 'ligne' : icône, nom, barre, valeur ; 'deux' : le nom et la valeur,
    la barre dessous entre ses bornes."""
    n = len(readings) + len(plain)
    two = layout == 'deux'
    rh = min(h // n, 70 if two else 60)
    font = 'HEADLINE' if rh >= lh('HEADLINE') + 4 and not two else 'TITLE' if not two else 'HEADLINE'
    s = lh('ICON_SMALL')
    name_col = max(caps_w(QUANTITIES[k][0]) for k, _ in readings)
    val_col = round(max(value_width(fmt(v, QUANTITIES[k][4]), font) for k, v in readings))
    for i in range(n):
        yy = y + i * rh
        if i:
            g.block(x + s + SMALL, yy, w - s - SMALL, 1, LINE)
        base = yy + (rh - lh(font)) // 2 + ascent(font) if not two else yy + SMALL + ascent(font)
        if i < len(readings):
            key, v = readings[i]
            q = QUANTITIES[key]
            hue = zone_of(q, v)
            frac = min(1, max(0, (v - q[2]) / (q[3] - q[2])))
            value = fmt(v, q[4])
            icy = yy + rh // 2 if not two else base - round(ascent(font) * 0.38)
            g.icon(x + s // 2, icy, q[1], 'ICON_SMALL', HUE[hue])
            caps(g, x + s + SMALL, base, q[0], 'BODY', MUTED, w=w - s - SMALL - val_col - GAP)
            draw_value(g, x, base, value, font, INK, w=w, align='right')
            if not two:
                bx = x + s + SMALL + round(name_col) + GAP
                bw = x + w - val_col - GAP - bx
                bar(g, bx, base - round(ascent(font) * 0.38), bw, 8, frac, hue, style, q)
            else:
                lo, hi = '%d' % q[2], '%d' % q[3]
                by = yy + SMALL + lh(font) + ONE
                cy = by + 12
                lw, hw = tw(lo, 'BODY'), tw(hi, 'BODY')
                g.d.text((x + s + SMALL, cy), lo, font=F['BODY'], fill=SUBTLE, anchor='lm')
                g.d.text((x + w, cy), hi, font=F['BODY'], fill=SUBTLE, anchor='rm')
                bx = x + s + SMALL + round(lw) + SMALL
                bar(g, bx, cy, x + w - round(hw) - SMALL - bx, 8, frac, hue, style, q)
        else:
            icon, value, name, tone = plain[i - len(readings)]
            plain_font = 'TITLE' if rh < lh('HEADLINE') + 4 else 'HEADLINE'
            pb = yy + (rh - lh(plain_font)) // 2 + ascent(plain_font)
            g.icon(x + s // 2, yy + rh // 2, icon, 'ICON_SMALL', v1.ACCENT if tone == 'on' else MUTED)
            vw = value_width(value, plain_font)
            caps(g, x + s + SMALL, pb, name, 'BODY', MUTED, w=w - s - SMALL - vw - GAP)
            draw_value(g, x, pb, value, plain_font, INK, w=w, align='right')


def page(music, readings, style, layout='ligne', plain=PLAIN):
    g = Glass()
    y = v7.header(g, music, INK)
    bottom = v6.band(g) - ONE if music else H - M
    rows(g, M + ONE, y, W - 2 * M - 2 * ONE, bottom - y, readings, style, plain, layout)
    return g


def scale_panel(key, values, style):
    """Une grandeur à cinq valeurs : la couleur de la barre change avec elle."""
    q = QUANTITIES[key]
    g = Glass()
    g.label(M + ONE, M + SMALL, '%s : de %s à %s %s' % (q[0], q[2], q[3], q[4]), 'TITLE', INK)
    text = v6.wrap('Règle de la ligne : ' + q[6], 'BODY', W - 2 * M - 2 * ONE, lines=3)
    for i, row in enumerate(text):
        g.label(M + ONE, M + SMALL + lh('TITLE') + i * lh('BODY'), row, 'BODY', MUTED, w=W - 2 * M - 2 * ONE)
    top = M + 3 * SMALL + lh('TITLE') + len(text) * lh('BODY')
    rows(g, M + ONE, top, W - 2 * M - 2 * ONE, H - M - top, [(key, v) for v in values], style, plain=[])
    return g


def main():
    os.makedirs(OUT, exist_ok=True)
    cells = []
    scenes = {'soir': [('temp', 26.8), ('hum', 54), ('lux', 320)], 'frais': [('temp', 17), ('hum', 78), ('lux', 12)]}
    for style, title in (('progress', 'Barre de progression'), ('zones', 'Piste à zones')):
        for music, scene in ((False, 'soir'), (True, 'frais')):
            g = page(music, scenes[scene], style)
            st = 'lecture' if music else 'sans_musique'
            g.save('page_%s_%s' % (style, st))
            cells.append((g.im, '%s · %s' % (title, 'en lecture' if music else 'sans musique'),
                          'le remplissage prend la teinte de la valeur' if style == 'progress'
                          else 'les zones atténuées, celle de la valeur à pleine teinte'))
    g = page(False, scenes['soir'], 'progress', layout='deux', plain=[])
    g.save('page_deux_lignes_sans_musique')
    cells.append((g.im, 'Deux lignes · sans musique', 'les bornes aux deux bouts de la barre, sans autre entité'))
    g = page(False, scenes['soir'], 'zones', layout='deux', plain=[])
    g.save('page_deux_lignes_zones_sans_musique')
    cells.append((g.im, 'Deux lignes, zones · sans musique', 'même ligne avec la piste à zones'))
    v1.planche(cells, 'planche_v8_lignes', 2, 0.9)
    panels = [(scale_panel('temp', [12, 17, 21.5, 26, 31], 'progress').im, 'Température', 'bleu sous 18, vert, ambre dès 24, rouge dès 28'),
              (scale_panel('hum', [15, 25, 50, 65, 80], 'progress').im, 'Humidité', 'ambre sous 30, vert, ambre dès 60, rouge dès 70'),
              (scale_panel('lux', [8, 90, 320, 650, 950], 'progress').im, 'Luminosité', 'violet, bleu, vert, ambre, rouge (dès 800 lx)')]
    v1.planche(panels, 'planche_v8_couleurs', 3, 0.75)


if __name__ == '__main__':
    main()
