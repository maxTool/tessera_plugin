# Grilles cotées v2 : piste A · Bandeau, heure en cartes (480x480, Waveshare 4B)

Généré par `maquettes.py`. Mêmes conventions que `../v1/cotes.md` ; seules changent les zones de l'heure et ce qui en dépend. Couleur des chiffres et du point : l'option `clock_colour` (ici Ambre).

## en lecture

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 33 | 33 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| carte minutes | 132 | 33 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| point des secondes | 120 | 73 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| jour | 33 | 52 | 414 | 26 | BODY_LARGE INK, droite |
| date | 33 | 78 | 414 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 33 | 133 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 174 | 133 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 315 | 133 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 33 | 187 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 174 | 187 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 315 | 187 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| bandeau | 33 | 242 | 414 | 205 | bloc CARD, rayon 20 |
| pochette | 46 | 255 | 67 | 67 | ui::picture, rayon 10 |
| logo Spotify | 126 | 248 | 27 | 27 | ICON_SMALL GOOD |
| badge | 160 | 252 | 274 | 19 | BODY MUTED, gauche |
| titre · artiste | 126 | 271 | 308 | 22 | TITLE INK, gauche |
| écoulé | 46 | 335 | 39 | 19 | BODY MUTED, droite |
| durée | 395 | 335 | 30 | 19 | BODY MUTED, gauche |
| progression | 98 | 341 | 284 | 7 | bloc TRACK, remplissage ACCENT, 7 px |
| touche volume - (tactile) | 46 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche précédent (tactile) | 126 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche pause (tactile) | 206 | 367 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 286 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche volume + (tactile) | 366 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |

## en pause

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 33 | 33 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| carte minutes | 132 | 33 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| point des secondes | 120 | 73 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| jour | 33 | 52 | 414 | 26 | BODY_LARGE INK, droite |
| date | 33 | 78 | 414 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 33 | 133 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 174 | 133 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 315 | 133 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 33 | 187 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 174 | 187 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 315 | 187 | 131 | 44 | compacte : ICON_SMALL, TITLE, BODY |
| bandeau | 33 | 242 | 414 | 205 | bloc CARD, rayon 20 |
| pochette | 46 | 255 | 67 | 67 | ui::picture, rayon 10 |
| logo Spotify | 126 | 248 | 27 | 27 | ICON_SMALL GOOD |
| badge | 160 | 252 | 274 | 19 | BODY MUTED, gauche |
| titre · artiste | 126 | 271 | 308 | 22 | TITLE INK, gauche |
| écoulé | 46 | 335 | 39 | 19 | BODY MUTED, droite |
| durée | 395 | 335 | 30 | 19 | BODY MUTED, gauche |
| progression | 98 | 341 | 284 | 7 | bloc TRACK, remplissage ACCENT, 7 px |
| touche volume - (tactile) | 46 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche précédent (tactile) | 126 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche lecture (tactile) | 206 | 367 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 286 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche volume + (tactile) | 366 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |

## sans musique

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 34 | 33 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| carte minutes | 250 | 33 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| point des secondes | 235 | 129 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| date | 33 | 249 | 414 | 26 | BODY_LARGE MUTED, centré |
| entité 1 | 33 | 288 | 129 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 175 | 288 | 129 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 317 | 288 | 129 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 33 | 374 | 129 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 175 | 374 | 129 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 317 | 374 | 129 | 73 | compacte : ICON_SMALL, TITLE, BODY |

