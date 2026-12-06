# Grilles cotées de la piste A · Bandeau

Généré par `maquettes.py`. Pixels de la vitre, origine en haut à gauche ; x, y le coin haut gauche, w x h la taille. Les tailles en mm passent par `ui::mm()` de l'écran ; les polices sont les `tessera::Font` de l'écran, à leur taille réelle.

# Waveshare ESP32-S3-Touch-LCD-4B (480x480, 170 dpi)

1 mm = 6.69 px ; marge `ui::mm(1)` = 7 px, écart `ui::mm(3)` = 20 px, petit écart `ui::mm(2)` = 13 px, touche `ui::mm(10)` = 67 px, barre 7 px. Images : oui. Polices (taille / hauteur de ligne) : DIGITS 64/76, VALUE 38/46, HEADLINE 27/33, TITLE 18/22, BODY_LARGE 21/26, BODY 16/19, ICON 42/43, ICON_SMALL 26/27, DIGITS_LARGE 150/177.

## Waveshare ESP32-S3-Touch-LCD-4B · en lecture

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 7 | 7 | 162 | 76 | DIGITS INK, gauche |
| jour | 7 | 26 | 466 | 26 | BODY_LARGE INK, droite |
| date | 7 | 52 | 466 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 7 | 96 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 166 | 96 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 325 | 96 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 182 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 166 | 182 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 325 | 182 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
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

## Waveshare ESP32-S3-Touch-LCD-4B · en pause

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 7 | 7 | 162 | 76 | DIGITS INK, gauche |
| jour | 7 | 26 | 466 | 26 | BODY_LARGE INK, droite |
| date | 7 | 52 | 466 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 7 | 96 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 166 | 96 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 325 | 96 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 7 | 182 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 166 | 182 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 325 | 182 | 146 | 73 | compacte : ICON_SMALL, TITLE, BODY |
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

## Waveshare ESP32-S3-Touch-LCD-4B · sans musique

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 7 | -6 | 466 | 177 | DIGITS_LARGE INK, centré |
| date | 7 | 153 | 466 | 26 | BODY_LARGE MUTED, centré |
| entité 1 | 7 | 199 | 146 | 130 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 2 | 166 | 199 | 146 | 130 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 3 | 325 | 199 | 146 | 130 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 4 | 7 | 342 | 146 | 130 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 5 | 166 | 342 | 146 | 130 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 6 | 325 | 342 | 146 | 130 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |

