# Design des écrans de veille

Maquettes des deux écrans de veille du plugin `veille` : **Veille : entités** (étape à part entière) et **Veille :
Spotify** (face de l'étape Musique). Une itération par dossier (`v1/`, `v2/`...), chacune avec ses PNG et le script qui
les génère. Aucune maquette n'engage le code : `veille_v<N>/` ne change qu'une fois une piste choisie.

## Contraintes d'un écran de veille Tessera

Rappel de `docs/FIRMWARE_API.md` (« A screensaver ») du dépôt tessera-plugins, appliqué à toutes les pistes :

- Thème sombre imposé sur vitre noire, couleurs par rôles uniquement (INK, MUTED, SUBTLE, CARD, RAISED, TRACK, LINE,
  ACCENT ; tons ACCENT, ALERT, GOOD), jamais une couleur en dur.
- Polices de l'écran seulement : Roboto (VALUE, HEADLINE, TITLE, BODY_LARGE, BODY), chiffres (DIGITS, DIGITS_LARGE :
  `0-9` et `:` seulement) et icônes MDI du jeu de Tessera (`components/smart_display/tile_icon_names.h`).
- Pas d'animation ; `on_tick` repeint une fois par seconde ce qui a changé.
- Touches d'au moins 10 mm (`ui::mm(10)`), tapées dans le noir.
- L'écran décale le tout d'1 mm par minute sur un cercle : garder au moins la marge de 5 mm.

## v1 : état des lieux et premières pistes (480x480)

Valeurs du Waveshare ESP32-S3-Touch-LCD-4B (look standard, 170 dpi, 1 mm = 6,7 px) : DIGITS_LARGE ≈ 150 px, DIGITS
64, VALUE 38, HEADLINE 27, BODY_LARGE 21, TITLE 18 (gras), BODY 16, ICON 42, ICON_SMALL 26 ; marge 33 px, écart 20 px.
Couleurs sombres de `theme.h` : vitre #000, CARD #1A1A1A, RAISED #282828, TRACK #2A2A2A, INK #DADADA, MUTED #999,
SUBTLE #8A8A8A, ACCENT #0A93D2, ALERT #F44336, GOOD #4CAF50.

| Fichier | Contenu |
|---|---|
| `v1/planche_actuel.png` | Le rendu de `veille_v1` recalculé d'après `veille.cpp` (entités et Spotify). |
| `v1/planche_entites.png` | Pistes A, B, C de « Veille : entités », avec 6 entités puis 8 dont une alerte. |
| `v1/planche_spotify.png` | Pistes A, B, C de « Veille : Spotify ». |
| `v1/actuel_*.png`, `v1/entites_*.png`, `v1/spotify_*.png` | Chaque maquette seule, en 480x480 exact. |
| `v1/maquettes.py` | Script Pillow qui régénère tout. |

Régénération (polices du dépôt Tessera, `MaxGramser/homeassistant_espscreen`, dossier `fonts/`) :

```sh
python3 design/v1/maquettes.py ../homeassistant_espscreen/fonts
```

### État des lieux (veille_v1 sur 480x480)

**Veille : entités.** Six entités donnent une grille 3x2 de cellules de 124x136 px. La cellule passe de justesse en
disposition empilée (110 px utiles pour 108 requis : à 2 px près selon les métriques LVGL, elle bascule en disposition
« icône à droite »). Les valeurs en VALUE 38 px n'ont que 98 px de large : « 21,5 °C » (122 px), « Fermée » (128),
« 1043 W » (129) et « Nuageux, 12° » (226) sont coupées net, sans points de suspension (`LV_LABEL_LONG_CLIP`). Les noms
aussi (« Lumière cuisi », « Consommatio »). L'heure en DIGITS 64 px occupe peu de place sur une vitre de veille.

**Veille : Spotify.** La vitre carrée n'est pas « large » (`width*10 >= height*13`), donc la colonne de textes et de
touches passe sous la pochette : il ne reste que 140 px (21 mm) pour la pochette, un tiers de la largeur. Les touches
passent à 10 mm (5 x 67 px + 4 x 13 px). Le reste est sain : badge vert, barre et durées, touche lecture en accent.

### Pistes « Veille : entités »

- **A · Cartes.** Heure (DIGITS) à gauche, jour et date sur deux lignes à droite. Deux colonnes de cartes larges
  (≈ 200 px) : icône dans une pastille (TRACK ; teinte accent si actif, rouge sombre si alerte), valeur en VALUE ou
  HEADLINE selon la place, nom en BODY. Lisible de loin, peu de coupures ; 8 entités en 4 rangs.
- **B · Horloge.** L'heure en DIGITS_LARGE au centre, la date dessous ; les entités sans cartes (style épuré), en
  colonnes séparées par des filets LINE : icône, valeur, nom centrés. Le plus « veille de chevet » ; à 8 entités les
  colonnes de 104 px coupent les valeurs longues.
- **C · Liste.** Même en-tête que A ; une ligne par entité : icône, nom à gauche, valeur alignée à droite, filets
  entre les lignes, un trait rouge devant une ligne en alerte. Supporte le mieux les valeurs longues (« Nuageux, 12° »,
  « Evening Drive ») et le passage à 8 entités.

### Pistes « Veille : Spotify »

- **A · Pochette à gauche.** Pochette de 32 mm (215 px) en haut à gauche, à sa droite badge et heure, titre sur deux
  lignes, artiste, album ; dessous, barre et durées puis les cinq touches sur toute la largeur. Proche de la
  disposition « large » actuelle, appliquée au carré.
- **B · Centrée.** Badge et heure en tête, grande pochette centrée (≈ 190 px), titre puis « artiste · album » centrés,
  barre à la largeur de la pochette avec les durées de part et d'autre, touches en bas.
- **C · Horloge et lecture.** L'heure et la date restent en tête comme sur la veille entités (continuité quand la
  musique s'arrête) ; la lecture dans une carte (pochette 20 mm, « Spotify · album », titre, artiste, barre) ; touches
  en bas.

Points ouverts avant de coder : la taille des valeurs (par cellule, comme ici, ou commune à toute la grille), le
comportement sur CYD 320x240 et 10,1" 1280x800 (planches v2 une fois la piste choisie), et pour Spotify sans durée
(radio) ou sans volume.
