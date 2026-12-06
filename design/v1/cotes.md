# Grilles cotées de la piste A · Bandeau

Généré par `maquettes.py`. Pixels de la vitre, origine en haut à gauche ; x, y le coin haut gauche, w x h la taille. Les tailles en mm passent par `ui::mm()` de l'écran ; les polices sont les `tessera::Font` de l'écran, à leur taille réelle.

# Waveshare ESP32-S3-Touch-LCD-4B (480x480, 170 dpi)

1 mm = 6.69 px ; marge `ui::mm(5)` = 33 px, écart `ui::mm(3)` = 20 px, petit écart `ui::mm(2)` = 13 px, touche `ui::mm(10)` = 67 px, barre 7 px. Images : oui. Polices (taille / hauteur de ligne) : DIGITS 64/76, VALUE 38/46, HEADLINE 27/33, TITLE 18/22, BODY_LARGE 21/26, BODY 16/19, ICON 42/43, ICON_SMALL 26/27, DIGITS_LARGE 150/177.

## Waveshare ESP32-S3-Touch-LCD-4B · en lecture

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 33 | 33 | 162 | 76 | DIGITS INK, gauche |
| jour | 33 | 52 | 414 | 26 | BODY_LARGE INK, droite |
| date | 33 | 78 | 414 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 33 | 122 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 175 | 122 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 317 | 122 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 33 | 182 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 175 | 182 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 317 | 182 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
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

## Waveshare ESP32-S3-Touch-LCD-4B · en pause

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 33 | 33 | 162 | 76 | DIGITS INK, gauche |
| jour | 33 | 52 | 414 | 26 | BODY_LARGE INK, droite |
| date | 33 | 78 | 414 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 33 | 122 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 2 | 175 | 122 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 3 | 317 | 122 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 4 | 33 | 182 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 5 | 175 | 182 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
| entité 6 | 317 | 182 | 129 | 47 | compacte : ICON_SMALL, TITLE, BODY |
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

## Waveshare ESP32-S3-Touch-LCD-4B · sans musique

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 33 | 20 | 414 | 177 | DIGITS_LARGE INK, centré |
| date | 33 | 179 | 414 | 26 | BODY_LARGE MUTED, centré |
| entité 1 | 33 | 225 | 129 | 104 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 2 | 175 | 225 | 129 | 104 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 3 | 317 | 225 | 129 | 104 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 4 | 33 | 342 | 129 | 104 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 5 | 175 | 342 | 129 | 104 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 6 | 317 | 342 | 129 | 104 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |

