# Grilles cotées v3 (480x480, Waveshare 4B, marge 7 px)

Généré par `maquettes.py`. Mêmes conventions que `../v1/cotes.md`.

## A · Météo dans l'en-tête · en lecture · 6 entités

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 7 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| carte minutes | 106 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| point des secondes | 94 | 47 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| date | 212 | 17 | 261 | 26 | BODY_LARGE MUTED, droite |
| icône météo | 255 | 43 | 43 | 43 | ICON MARK_AMBER |
| température | 305 | 48 | 65 | 33 | HEADLINE INK, gauche |
| état météo | 383 | 52 | 89 | 26 | BODY_LARGE MUTED, gauche |
| ligne météo | 255 | 43 | 217 | 43 | ICON couleur de l'état, HEADLINE INK, BODY_LARGE MUTED |
| bandeau | 7 | 268 | 466 | 205 | bloc CARD, rayon 20 |
| pochette | 20 | 281 | 67 | 67 | ui::picture, rayon 10 |
| logo Spotify | 100 | 274 | 27 | 27 | ICON_SMALL GOOD |
| badge | 134 | 278 | 326 | 19 | BODY MUTED, gauche |
| titre · artiste | 100 | 297 | 360 | 22 | TITLE INK, gauche |
| écoulé | 20 | 361 | 39 | 19 | BODY MUTED, droite |
| durée | 421 | 361 | 30 | 19 | BODY MUTED, gauche |
| progression | 72 | 367 | 336 | 7 | bloc TRACK, remplissage ACCENT, 7 px |
| touche volume - (tactile) | 32 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche précédent (tactile) | 119 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche pause (tactile) | 206 | 393 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 293 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche volume + (tactile) | 380 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| entité 1 | 7 | 104 | 150 | 75 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 164 | 104 | 150 | 75 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 321 | 104 | 150 | 75 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 186 | 150 | 75 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 164 | 186 | 150 | 75 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 321 | 186 | 150 | 75 | compacte : ICON_SMALL, TITLE, BODY |

## A · Météo dans l'en-tête · sans musique · 6 entités

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 34 | 7 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| carte minutes | 250 | 7 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| point des secondes | 235 | 103 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| date | 14 | 232 | 209 | 26 | BODY_LARGE MUTED, gauche |
| icône météo | 248 | 223 | 43 | 43 | ICON MARK_AMBER |
| température | 298 | 228 | 65 | 33 | HEADLINE INK, gauche |
| état météo | 376 | 232 | 89 | 26 | BODY_LARGE MUTED, gauche |
| ligne météo | 248 | 223 | 217 | 43 | ICON couleur de l'état, HEADLINE INK, BODY_LARGE MUTED |
| entité 1 | 7 | 279 | 146 | 90 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 166 | 279 | 146 | 90 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 325 | 279 | 146 | 90 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 382 | 146 | 90 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 166 | 382 | 146 | 90 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 325 | 382 | 146 | 90 | compacte : ICON_SMALL, TITLE, BODY |

## B · Bandeau météo · en lecture · 6 entités

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 7 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| carte minutes | 106 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| point des secondes | 94 | 47 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| jour | 212 | 26 | 261 | 26 | BODY_LARGE INK, droite |
| date | 212 | 52 | 261 | 26 | BODY_LARGE MUTED, droite |
| bandeau météo | 7 | 104 | 466 | 57 | bloc CARD, rayon 13 |
| icône météo | 20 | 111 | 43 | 43 | ICON MARK_AMBER |
| température | 70 | 116 | 65 | 33 | HEADLINE INK, gauche |
| état météo | 148 | 120 | 89 | 26 | BODY_LARGE MUTED, gauche |
| ligne météo | 20 | 111 | 217 | 43 | ICON couleur de l'état, HEADLINE INK, BODY_LARGE MUTED |
| humidité et vent | 249 | 104 | 210 | 57 | ICON_SMALL MUTED, BODY_LARGE MUTED |
| bandeau | 7 | 268 | 466 | 205 | bloc CARD, rayon 20 |
| pochette | 20 | 281 | 67 | 67 | ui::picture, rayon 10 |
| logo Spotify | 100 | 274 | 27 | 27 | ICON_SMALL GOOD |
| badge | 134 | 278 | 326 | 19 | BODY MUTED, gauche |
| titre · artiste | 100 | 297 | 360 | 22 | TITLE INK, gauche |
| écoulé | 20 | 361 | 39 | 19 | BODY MUTED, droite |
| durée | 421 | 361 | 30 | 19 | BODY MUTED, gauche |
| progression | 72 | 367 | 336 | 7 | bloc TRACK, remplissage ACCENT, 7 px |
| touche volume - (tactile) | 32 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche précédent (tactile) | 119 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche pause (tactile) | 206 | 393 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 293 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche volume + (tactile) | 380 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| entité 1 | 7 | 168 | 150 | 43 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 164 | 168 | 150 | 43 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 321 | 168 | 150 | 43 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 218 | 150 | 43 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 164 | 218 | 150 | 43 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 321 | 218 | 150 | 43 | compacte : ICON_SMALL, TITLE, BODY |

## B · Bandeau météo · sans musique · 6 entités

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 34 | 7 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| carte minutes | 250 | 7 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| point des secondes | 235 | 103 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| date | 7 | 217 | 466 | 26 | BODY_LARGE MUTED, centré |
| bandeau météo | 7 | 250 | 466 | 57 | bloc CARD, rayon 13 |
| icône météo | 20 | 257 | 43 | 43 | ICON MARK_AMBER |
| température | 70 | 262 | 65 | 33 | HEADLINE INK, gauche |
| état météo | 148 | 266 | 89 | 26 | BODY_LARGE MUTED, gauche |
| ligne météo | 20 | 257 | 217 | 43 | ICON couleur de l'état, HEADLINE INK, BODY_LARGE MUTED |
| humidité et vent | 249 | 250 | 210 | 57 | ICON_SMALL MUTED, BODY_LARGE MUTED |
| entité 1 | 7 | 320 | 146 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 166 | 320 | 146 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 325 | 320 | 146 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 403 | 146 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 166 | 403 | 146 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 325 | 403 | 146 | 70 | compacte : ICON_SMALL, TITLE, BODY |

