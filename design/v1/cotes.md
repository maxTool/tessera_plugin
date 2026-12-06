# Grilles cotées (480x480, Waveshare 4B)

Généré par `maquettes.py`. Pixels de la vitre, origine en haut à gauche ; x, y le coin haut gauche, w x h la taille. 1 mm = 6.69 px (170 dpi) ; marge `ui::mm(5)` = 33 px, écart `ui::mm(3)` = 20 px, petit écart `ui::mm(2)` = 13 px, touche `ui::mm(10)` = 67 px. Hauteurs de ligne : DIGITS_LARGE 177, DIGITS 76, VALUE 46, HEADLINE 33, TITLE 22, BODY_LARGE 26, BODY 19, ICON 43, ICON_SMALL 27.

## A · Bandeau · en lecture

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

## A · Bandeau · en pause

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

## A · Bandeau · sans musique

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 33 | 20 | 414 | 177 | DIGITS_LARGE INK, centré |
| date | 33 | 177 | 414 | 26 | BODY_LARGE MUTED, centré |
| entité 1 | 33 | 223 | 129 | 105 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 2 | 175 | 223 | 129 | 105 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 3 | 317 | 223 | 129 | 105 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 4 | 33 | 341 | 129 | 105 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 5 | 175 | 341 | 129 | 105 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 6 | 317 | 341 | 129 | 105 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |

## B · Deux colonnes · en lecture

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| pochette | 33 | 33 | 215 | 215 | ui::picture, rayon 13 |
| titre | 33 | 261 | 215 | 33 | HEADLINE INK, gauche |
| artiste | 33 | 294 | 215 | 26 | BODY_LARGE MUTED, gauche |
| progression | 33 | 333 | 215 | 7 | bloc TRACK, remplissage ACCENT, 7 px |
| écoulé | 33 | 347 | 30 | 19 | BODY MUTED, gauche |
| durée | 33 | 347 | 215 | 19 | BODY MUTED, droite |
| touche précédent (tactile) | 33 | 380 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche pause (tactile) | 107 | 380 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 181 | 380 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| logo Spotify | 421 | 33 | 27 | 27 | ICON_SMALL GOOD |
| heure | 268 | 53 | 162 | 76 | DIGITS INK, gauche |
| date | 268 | 122 | 179 | 26 | BODY_LARGE MUTED, gauche |
| entité 1 | 268 | 169 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 2 | 268 | 215 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 3 | 268 | 261 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 4 | 268 | 307 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 5 | 268 | 353 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 6 | 268 | 399 | 179 | 46 | ligne, filet LINE au-dessus |

## B · Deux colonnes · en pause

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| pochette | 33 | 33 | 215 | 215 | ui::picture, rayon 13 |
| titre | 33 | 261 | 215 | 33 | HEADLINE INK, gauche |
| artiste | 33 | 294 | 215 | 26 | BODY_LARGE MUTED, gauche |
| progression | 33 | 333 | 215 | 7 | bloc TRACK, remplissage ACCENT, 7 px |
| écoulé | 33 | 347 | 30 | 19 | BODY MUTED, gauche |
| durée | 33 | 347 | 215 | 19 | BODY MUTED, droite |
| touche précédent (tactile) | 33 | 380 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche lecture (tactile) | 107 | 380 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 181 | 380 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| logo Spotify | 421 | 33 | 27 | 27 | ICON_SMALL GOOD |
| heure | 268 | 53 | 162 | 76 | DIGITS INK, gauche |
| date | 268 | 122 | 179 | 26 | BODY_LARGE MUTED, gauche |
| entité 1 | 268 | 169 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 2 | 268 | 215 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 3 | 268 | 261 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 4 | 268 | 307 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 5 | 268 | 353 | 179 | 46 | ligne, filet LINE au-dessus |
| entité 6 | 268 | 399 | 179 | 46 | ligne, filet LINE au-dessus |

## B · Deux colonnes · sans musique

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| heure | 33 | 33 | 162 | 76 | DIGITS INK, gauche |
| jour | 33 | 52 | 414 | 26 | BODY_LARGE INK, droite |
| date | 33 | 78 | 414 | 26 | BODY_LARGE MUTED, droite |
| entité 1 | 33 | 129 | 414 | 53 | ligne, filet LINE au-dessus |
| entité 2 | 33 | 182 | 414 | 53 | ligne, filet LINE au-dessus |
| entité 3 | 33 | 235 | 414 | 53 | ligne, filet LINE au-dessus |
| entité 4 | 33 | 288 | 414 | 53 | ligne, filet LINE au-dessus |
| entité 5 | 33 | 341 | 414 | 53 | ligne, filet LINE au-dessus |
| entité 6 | 33 | 394 | 414 | 53 | ligne, filet LINE au-dessus |

## C · Mosaïque · en lecture

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte de l'heure | 33 | 33 | 271 | 114 | bloc CARD, rayon 20 |
| heure | 53 | 43 | 162 | 76 | DIGITS INK, gauche |
| date | 53 | 109 | 159 | 19 | BODY MUTED, gauche |
| carte météo | 317 | 33 | 129 | 114 | bloc CARD, rayon 20 |
| icône météo | 360 | 43 | 43 | 43 | ICON INK |
| température | 317 | 86 | 129 | 33 | HEADLINE INK, centré |
| état météo | 317 | 116 | 129 | 19 | BODY MUTED, centré |
| entité 1 | 33 | 160 | 129 | 107 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 2 | 175 | 160 | 129 | 107 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 3 | 317 | 160 | 129 | 107 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| carte musique | 33 | 280 | 414 | 167 | bloc CARD, rayon 20 |
| pochette | 46 | 293 | 141 | 141 | ui::picture, rayon 10 |
| logo Spotify | 408 | 291 | 27 | 27 | ICON_SMALL GOOD |
| titre | 207 | 293 | 193 | 22 | TITLE INK, gauche |
| artiste | 207 | 315 | 227 | 19 | BODY MUTED, gauche |
| progression | 207 | 347 | 227 | 7 | bloc TRACK, remplissage ACCENT, 7 px, sans durées |
| touche précédent (tactile) | 207 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche pause (tactile) | 287 | 367 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 367 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |

## C · Mosaïque · en pause

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte de l'heure | 33 | 33 | 271 | 114 | bloc CARD, rayon 20 |
| heure | 53 | 43 | 162 | 76 | DIGITS INK, gauche |
| date | 53 | 109 | 159 | 19 | BODY MUTED, gauche |
| carte météo | 317 | 33 | 129 | 114 | bloc CARD, rayon 20 |
| icône météo | 360 | 43 | 43 | 43 | ICON INK |
| température | 317 | 86 | 129 | 33 | HEADLINE INK, centré |
| état météo | 317 | 116 | 129 | 19 | BODY MUTED, centré |
| entité 1 | 33 | 160 | 129 | 107 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 2 | 175 | 160 | 129 | 107 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 3 | 317 | 160 | 129 | 107 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| carte musique | 33 | 280 | 414 | 167 | bloc CARD, rayon 20 |
| pochette | 46 | 293 | 141 | 141 | ui::picture, rayon 10 |
| logo Spotify | 408 | 291 | 27 | 27 | ICON_SMALL GOOD |
| titre | 207 | 293 | 193 | 22 | TITLE INK, gauche |
| artiste | 207 | 315 | 227 | 19 | BODY MUTED, gauche |
| progression | 207 | 347 | 227 | 7 | bloc TRACK, remplissage ACCENT, 7 px, sans durées |
| touche précédent (tactile) | 207 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |
| touche lecture (tactile) | 287 | 367 | 67 | 67 | rond ACCENT, ICON ON_ACCENT ; 10.0 mm |
| touche suivant (tactile) | 367 | 367 | 67 | 67 | rond RAISED, ICON INK ; 10.0 mm |

## C · Mosaïque · sans musique

| Zone | x | y | w | h | Détail |
|---|---:|---:|---:|---:|---|
| carte de l'heure | 33 | 33 | 271 | 114 | bloc CARD, rayon 20 |
| heure | 53 | 43 | 162 | 76 | DIGITS INK, gauche |
| date | 53 | 109 | 159 | 19 | BODY MUTED, gauche |
| carte météo | 317 | 33 | 129 | 114 | bloc CARD, rayon 20 |
| icône météo | 360 | 43 | 43 | 43 | ICON INK |
| température | 317 | 86 | 129 | 33 | HEADLINE INK, centré |
| état météo | 317 | 116 | 129 | 19 | BODY MUTED, centré |
| entité 1 | 33 | 160 | 129 | 137 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 2 | 175 | 160 | 129 | 137 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 3 | 317 | 160 | 129 | 137 | empilée : ICON_SMALL, VALUE, BODY, centrés |
| entité 4 | 104 | 310 | 129 | 137 | empilée : ICON_SMALL, HEADLINE, BODY, centrés |
| entité 5 | 246 | 310 | 129 | 137 | empilée : ICON_SMALL, VALUE, BODY, centrés |

