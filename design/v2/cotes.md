# Grilles cotées v2 : piste A · Bandeau, heure en cartes (480x480, Waveshare 4B)

Généré par `maquettes.py`. Mêmes conventions que `../v1/cotes.md` ; seules changent les zones de l'heure et ce qui en dépend. Couleur des chiffres et du point : l'option `clock_colour` (ici Ambre).

## en lecture

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 7 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| carte minutes | 106 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| point des secondes | 94 | 47 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| jour | 7 | 26 | 466 | 26 | BODY_LARGE INK, droite |
| date | 7 | 52 | 466 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 7 | 107 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 165 | 107 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 323 | 107 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 187 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 165 | 187 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 323 | 187 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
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

## en pause

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 7 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| carte minutes | 106 | 7 | 86 | 90 | bloc CARD rayon 13 ; DIGITS MARK_AMBER centré à 7 px du haut ; charnière PAGE 2 px |
| point des secondes | 94 | 47 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| jour | 7 | 26 | 466 | 26 | BODY_LARGE INK, droite |
| date | 7 | 52 | 466 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 7 | 107 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 165 | 107 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 323 | 107 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 187 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 165 | 187 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 323 | 187 | 148 | 70 | compacte : ICON_SMALL, TITLE, BODY |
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
| touche lecture (tactile) | 206 | 393 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 293 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche volume + (tactile) | 380 | 393 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |

## sans musique

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte heures | 34 | 7 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| carte minutes | 250 | 7 | 196 | 203 | bloc CARD rayon 13 ; DIGITS_LARGE MARK_AMBER centré à 13 px du haut ; charnière PAGE 2 px |
| point des secondes | 235 | 103 | 10 | 10 | rond MARK_AMBER, allumé les secondes paires |
| date | 7 | 223 | 466 | 26 | BODY_LARGE MUTED, centré |
| entité 1 | 7 | 262 | 146 | 99 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 2 | 166 | 262 | 146 | 99 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 3 | 325 | 262 | 146 | 99 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 4 | 7 | 374 | 146 | 99 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 5 | 166 | 374 | 146 | 99 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 6 | 325 | 374 | 146 | 99 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |

