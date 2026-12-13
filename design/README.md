# Design de la page de veille

Maquettes de la page de veille du plugin `veille` : **une seule page** qui réunit l'heure et la date, l'état de
quelques entités (températures, météo, lampes) et Spotify en cours de lecture avec ses touches. Une itération par
dossier (`v1/`, `v2/`...), chacune avec ses PNG et le script qui les génère. Aucune maquette n'engage le code :
`veille_v<N>/` ne change qu'une fois une piste choisie.

## Contraintes d'un écran de veille Tessera

D'après `docs/FIRMWARE_API.md` (« A screensaver ») du dépôt tessera-plugins, pour toutes les pistes :

- Thème sombre imposé sur vitre noire, couleurs par rôles uniquement (INK, MUTED, SUBTLE, CARD, RAISED, TRACK, LINE,
  ACCENT ; tons ACCENT, ALERT, GOOD), jamais une couleur en dur.
- Polices de l'écran seulement : Roboto (VALUE, HEADLINE, TITLE, BODY_LARGE, BODY), chiffres (DIGITS, DIGITS_LARGE :
  `0-9` et `:` seulement) et icônes MDI du jeu de Tessera (`components/smart_display/tile_icon_names.h`).
- Pas d'animation : `on_tick` repeint une fois par seconde ce qui a changé (heure, progression).
- Touches d'au moins 10 mm, tapées dans le noir : `ui::mm(10)` = **67 px** sur la 4B (170 dpi ; la dalle carrée de
  4" fait environ 72 mm de côté, pas 86).
- L'écran décale le tout d'1 mm au plus chaque minute : la marge au bord de la dalle est de 1 mm (7 px), le minimum
  pour que rien ne sorte de l'écran (5 mm, 33 px, avant la 0.2.2 de veille_v2).
- Une étape à part entière ne lit qu'une entité : le capteur Home Assistant porte les entités et la musique (titre,
  artiste, état, durée, position, lecteur), et reprend l'image du lecteur comme sa propre `picture` pour la pochette.
  La progression avance chaque seconde à l'écran (`position_now()` de `veille_logic.h`) ; seule la touche
  lecture/pause attend le retour de Home Assistant pour changer d'icône.

## v1 : page unique, trois pistes, trois états (480x480)

Valeurs de la Waveshare ESP32-S3-Touch-LCD-4B (look standard, LOOK_SCALE 1) : DIGITS_LARGE 150 px, DIGITS 64, VALUE
38, HEADLINE 27, BODY_LARGE 21, TITLE 18 (gras), BODY 16, ICON 42, ICON_SMALL 26. Marge 7 px (1 mm), écart 20 px
(3 mm), petit écart 13 px (2 mm). Couleurs sombres de `theme.h` : vitre #000, CARD #1A1A1A, RAISED #282828, TRACK
#2A2A2A, INK #DADADA, MUTED #999, SUBTLE #8A8A8A, ACCENT #0A93D2, ALERT #F44336, GOOD #4CAF50.

**Piste retenue : A · Bandeau**, pour la Waveshare ESP32-S3-Touch-LCD-4B seulement (480x480).

| Fichier | Contenu |
|---|---|
| `v1/planche_bandeau_4b.png` | La piste retenue dans ses trois états : en lecture, en pause, sans musique. |
| `v1/cotes_bandeau_4b.png` | La piste retenue en lecture, en x2, chaque zone tracée et cotée (cyan : zones tactiles). |
| `v1/cotes.md` | Toutes les zones de la piste retenue, pour chaque état : x, y, w, h en pixels, police et rôle. À reprendre tel quel dans le code. |
| `v1/page_a_bandeau_<état>.png` | La piste retenue, chaque état seul, en 480x480 exact. |
| `v1/planche_page_unique.png`, `v1/page_b_*`, `v1/page_c_*` | Les trois pistes comparées, pour mémoire. |
| `v1/maquettes.py` | Script Pillow qui régénère tout. |

Régénération (polices du dépôt Tessera, `MaxGramser/homeassistant_espscreen`, dossier `fonts/`) :

```sh
python3 design/v1/maquettes.py ../homeassistant_espscreen/fonts
```

Données d'exemple : 6 entités (météo « Nuageux 12 °C », trois températures, une lampe allumée en accent, une lampe
éteinte), et « Evening Drive » de Nova Coast, à 1:21 sur 3:34.

### A · Bandeau

En-tête : heure en DIGITS à gauche, jour et date à droite. Les entités en cartes compactes, 3 colonnes de 129 px (icône,
valeur en TITLE, nom en BODY). En bas, une carte musique de 414x205 px : pochette de 67 px, logo Spotify et « Spotify »
(ou « Spotify · En pause »), « titre · artiste » en TITLE, durées de part et d'autre de la barre, et **cinq touches**
de 67 px (volume -, précédent, lecture/pause, suivant, volume +), espacées de 13 px. Sans musique : grande heure en
DIGITS_LARGE au centre, les entités en cartes empilées (icône, valeur en HEADLINE, nom).

- Entités : 6 au plus avec la musique (2 rangs de 3), 6 sans. Au-delà, les cellules passent sous 47 px de haut.
- La seule piste où le volume tient sur 480x480.

### B · Deux colonnes

À gauche, la musique : pochette de 215 px, titre en HEADLINE, artiste (« En pause · » devant en pause), barre et
durées, trois touches de 67 px (précédent, lecture/pause, suivant) espacées de 7 px. À droite (179 px) : logo Spotify,
heure en DIGITS, date, puis une ligne par entité (valeur en TITLE, nom en BODY, filets LINE). Sans musique : en-tête
pleine largeur et une liste d'une ligne par entité, le nom à gauche et la valeur en HEADLINE à droite.

- La plus grande pochette ; la plus lisible pour la musique.
- Pas de place pour le volume. L'heure reste en DIGITS (64 px).
- Entités : 6 au plus (lignes de 46 px) ; au-delà, il faudrait passer à une seule ligne par entité.

### C · Mosaïque

Tout en cartes sur 3 colonnes de 129 px. Rang 1 : carte de l'heure (2 colonnes, DIGITS et date en BODY) et carte météo
(icône d'état en ICON, température en HEADLINE, état). Rang 2 : trois entités empilées (icône, valeur en HEADLINE, nom).
Rang 3 : carte musique de 414x167 px avec pochette de 141 px, titre, artiste, barre sans durées et trois touches de
67 px. Sans musique : les entités suivantes prennent la place de la carte musique (jusqu'à 6 cartes).

- La plus homogène avec les tuiles de Tessera ; la météo a sa place propre.
- Avec la musique, 4 entités seulement (météo et 3) ; les suivantes réapparaissent quand la musique s'arrête.

### Ce qui est raisonnable sur 480x480

Avec la musique, 3 à 6 entités en plus de l'heure : 6 dans A et B, 4 dans C. Au-delà de 6, les valeurs doivent
descendre en TITLE (18 px) et ne se lisent plus de loin ; mieux vaut faire passer les autres entités après la musique
(états « sans musique ») ou en faire une seconde étape de veille.

La piste A est conçue pour la 4B seulement ; les autres écrans Tessera ne sont pas visés.

## v2 : l'heure en cartes à rabat (480x480)

La piste A « Bandeau » de la v1, avec l'heure dans le style du plugin d'exemple `flip_clock` de Tessera : deux cartes
CARD (heures, minutes) aux coins arrondis de 2 mm, les chiffres centrés, une charnière noire (PAGE) de 2 px en travers à
mi-hauteur, et un point entre les cartes, allumé les secondes paires (repeint par `on_tick`, sans animation).

| Fichier | Contenu |
|---|---|
| `v2/planche_flip.png` | Les trois états (lecture, pause, sans musique), heure en ambre. |
| `v2/nuancier_heure.png` | Le haut de la page sans musique dans chacune des six couleurs de l'option. |
| `v2/cotes_flip.png`, `v2/cotes.md` | Grilles cotées (x2) et toutes les zones, en lecture et sans musique. |
| `v2/maquettes.py` | Script qui régénère la v2 (reprend les primitives de `v1/maquettes.py`). |

- **Avec musique** : cartes en DIGITS (64 px), 86x90 px chacune, écart 13 px, en haut à gauche ; jour et date à
  droite. Les cellules des entités perdent 6 px de haut (41 px au lieu de 47).
- **Sans musique** : cartes en DIGITS_LARGE (150 px), 196x203 px chacune, écart 20 px, centrées ; la date dessous ;
  les 6 entités en 3x2.

### Option « Couleur de l'heure »

Une option `clock_colour` de type `choice` dans le manifeste (menus du plugin, dans les réglages de l'étape de veille).
Tessera interdit les couleurs en dur : chaque choix est un rôle du thème, la même couleur la nuit et le jour. Les
chiffres et le point des secondes prennent la couleur ; les cartes restent CARD.

| Valeur | Libellé | Rôle |
|---|---|---|
| `amber` (défaut) | Ambre | `theme::MARK_AMBER` |
| `white` | Blanc | `theme::INK` |
| `blue` | Bleu | `theme::ACCENT` |
| `green` | Vert | `theme::MARK_GREEN` |
| `purple` | Violet | `theme::MARK_PURPLE` |
| `red` | Rouge (nuit) | `Tone::ALERT` (`ui::set_tone`) |

## v3 : la météo toujours visible et des tuiles qui suivent le nombre d'entités (480x480)

Marge de 1 mm. La météo n'est plus une des entités : elle a sa ligne, avec ou sans lecteur, et les 6 entités au plus
restent pour le reste.

| Fichier | Contenu |
|---|---|
| `v3/planche_a.png` | Piste A, météo dans l'en-tête : 1 à 6 entités, en lecture puis sans musique (affiché x0,75). |
| `v3/planche_b.png` | Piste B, bandeau météo : idem. |
| `v3/nuancier_meteo.png` | Les 15 états de la météo de Home Assistant : icône, couleur (rôle du thème), libellé court. |
| `v3/cotes.md` | Les zones des deux pistes, à 6 entités, en lecture et sans musique. |
| `v3/maquettes.py` | Script qui régénère la v3 (reprend `v1/` et `v2/`). |

**La météo sur une ligne** : l'icône de son état en ICON, colorée selon l'état (ambre pour le soleil, l'éclaircie et
l'orage, violet pour la nuit claire, bleu pour la pluie, blanc pour les nuages, la neige et le vent, rouge pour
l'exceptionnel), la température en HEADLINE, un libellé court du plugin en BODY_LARGE (traduit, plutôt que le texte de
Home Assistant, trop long : « Éclaircies »), coupé de points s'il manque de place.

- **A · Météo dans l'en-tête** : avec la musique, à droite des cartes de l'heure, sous la date ; sans musique, sur la
  ligne de la date, à droite. Ne prend aucune hauteur.
- **B · Bandeau météo** : une carte pleine largeur sous l'heure, avec l'humidité et le vent à droite. Plus visible,
  mais 49 px de moins pour les tuiles.

**Les tuiles** : 1, 2 ou 3 rangs, les plus pleins en haut, chaque rang sur toute la largeur (5 entités : 3 + 2, la
seconde rangée plus large). On garde la répartition dont la tuile la plus étroite est la plus proche de 2,2 fois plus
large que haute, sans descendre sous 18 mm de large ni sous la hauteur d'une valeur et de son nom.

Côté Home Assistant, un seul attribut de plus (le capteur en a 15 sur 16) : `weather`, une liste `[état, température]`
de l'entité météo choisie dans le modèle (piste A retenue, intégrée à veille_v2 0.2.3 ; l'humidité et le vent de la
piste B ne sont pas envoyés).

## v4 : bandeau météo, heure toujours au centre, icônes au choix (480x480)

La piste B de la v3 (bandeau météo pleine largeur, avec l'humidité et le vent) au lieu de la piste A ; l'heure toujours
au centre ; le jour et la date à droite ; les icônes des entités au choix de la personne.

| Fichier | Contenu |
|---|---|
| `v4/planche_v4.png` | 2, 4 et 6 entités, en lecture puis sans musique. |
| `v4/cotes.md` | Les zones à 6 entités, en lecture et sans musique. |
| `v4/maquettes.py` | Script qui régénère la v4 (reprend `v3/`). |

- **Avec la musique** : les cartes de l'heure en DIGITS au centre, le jour et la date sur deux lignes dans la place à
  leur droite ; dessous, le bandeau météo, les tuiles et le bandeau musique.
- **Sans musique** : les cartes en DIGITS_LARGE au centre ; dessous, le jour et la date alignés à droite ; le bandeau
  météo ; les tuiles.
- **Retour à la piste A pour la météo** (veille_v2 0.2.4) : le bandeau météo n'est finalement pas retenu. L'heure
  reste au centre ; avec la musique, la météo est à sa gauche (l'icône au-dessus de la température) et le jour et la
  date à sa droite ; sans musique, sous la grande heure, la météo à gauche et la date à droite d'une même ligne. Rendu
  réel : `veille_v2/preview/page_lecture.png` et `page_sans_musique.png`.
- **Icônes au choix** : le salon prend `mdi:sofa`, la lampe `mdi:ceiling-light`. Une tuile basse prend une valeur plus
  petite (TITLE) pour que sa valeur et son nom tiennent dans sa hauteur.

## v5 : quatre directions de couleurs, d'après l'écran réel (480x480)

À partir des photos de veille_v2 0.3.1 sur la 4B et de ses vraies données (météo, 20,5 °C, 38,4 %, 23,2 lx, Core,
Kiné à 16:00, un podcast). Chaque couleur est une de celles que le plugin sait déjà donner (rôles sombres du thème,
fonds vert, violet et rouge à 30 %).

| Fichier | Contenu |
|---|---|
| `v5/planche_v5.png` | Les quatre directions, en lecture et sans musique (affiché x0,75). |
| `v5/reglages.md` | Les réglages de veille_v2 qui donnent chaque direction. |
| `v5/maquettes.py` | Script qui régénère la v5 (reprend `v1/` et `v2/`). |

- **A · Ambre de nuit** : une seule teinte chaude (heure, date, valeurs en ambre, tuiles CARD, l'agenda sur fond
  ambre). Douce la nuit. Disposition actuelle, réglable sans code.
- **B · Bleu glacier** : heure blanche, date bleue, tuiles sur fond bleu, texte blanc, l'agenda en bleu. Calme.
  Disposition actuelle, réglable sans code.
- **C · Jardin** : ton sur ton par famille (températures ambre, eau bleue, lumière violette, système vert, agenda
  rouge), heure et date vertes. Bandeau musique compact : les durées sur la ligne de « Spotify », le titre puis
  l'artiste sur deux lignes, une barre fine ; les tuiles gagnent 24 px. Demande du code pour le bandeau.
- **D · Minimal** : sans fonds de tuile, une ligne par entité (icône, nom, valeur à droite, filets), blanc, l'agenda en
  ambre ; bandeau compact. Le plus sombre la nuit. Demande du code pour la liste et le bandeau.

## v6 : la typographie (480x480)

Les points retenus après les photos de l'écran (1 à 5 ; le 6, la typographie française « 16 h 00 », écarté). Les
polices restent celles de l'écran ; seules changent leur répartition et leur mise en page.

| Fichier | Contenu |
|---|---|
| `v6/planche_v6.png` | Glance Minimal et Glance Screensaver (tuiles neutres), en lecture et sans musique. |
| `v6/maquettes.py` | Script qui régénère la v6 (reprend `v5/`). |

1. **Valeurs** : le nombre dans la plus grande police qui tient (DIGITS, VALUE, HEADLINE ou TITLE), l'unité en BODY
   gris juste après, sur la même ligne de base (« 20,5 °C », « 38,4 % »). Une heure (« 16:00 ») ou un texte
   (« À jour ») reste entier.
2. **Hiérarchie** : valeurs en INK, noms en MUTED, petites étiquettes (jour, état météo, « SPOTIFY ») en SUBTLE.
3. **Petites capitales espacées** (BODY, 1 px entre les lettres) pour les noms des entités, le jour, l'état météo et
   la ligne « SPOTIFY · artiste ».
4. **Lignes de base alignées** : le nom et la valeur d'une ligne de la liste, le nombre et son unité, la température
   et la date sous la grande heure.
5. **Deux lignes** plutôt que « … » : le titre du morceau, les noms des tuiles en plusieurs mots ; l'artiste passe sur
   la ligne « SPOTIFY · artiste ».

## v7 : la température, l'humidité et la luminosité en jauges (480x480)

Un style moderne, inspiré d'un tableau de bord : trois cartes sombres (CARD), un anneau ouvert de 270° par grandeur
(un point blanc au bout de l'arc), le nombre au milieu avec son unité en petit (typographie v6), l'icône dans
l'ouverture de l'anneau, le nom en petites capitales dessous. Sous la grande heure sans musique ; en lecture sous
l'en-tête et au-dessus du bandeau musique. Visuel seulement : rien n'engage le code.

| Fichier | Contenu |
|---|---|
| `v7/planche_v7_palettes.png` | Les cinq palettes, sans musique. |
| `v7/planche_v7_lecture.png` | Les cinq palettes, en lecture. |
| `v7/planche_v7_styles.png` | L'anneau continu et l'anneau segmenté. |
| `v7/page_<palette>_<état>.png` | Chaque page seule, en 480x480 exact. |
| `v7/maquettes.py` | Script qui régénère la v7 (reprend `v6/`). |

| Palette | Température | Humidité | Luminosité | Rail |
|---|---|---|---|---|
| A · Sémantique | CHART_3 (corail) | MARK_BLUE | MARK_AMBER | TRACK |
| B · Néon | ENERGY_BATTERY_IN (rose) | ENERGY_BATTERY_OUT (cyan) | CHART_5 (violet) | TRACK |
| C · Bleu Tessera | ACCENT | ACCENT | ACCENT | TRACK |
| D · Seuils | MARK_AMBER / GOOD / ALERT selon la valeur, les trois jauges | | | TRACK |
| E · Ambre (nuit) | ENERGY_SOLAR | MARK_AMBER | CHART_2, heure en MARK_AMBER | AMBER_TRACK |

Compatibilité avec le code (vérifiée dans l'API des plugins et le firmware) :

- **Anneau** : un `lv_arc` (LV_USE_ARC = 1 ; le plugin `air_quality` du dépôt tessera-plugins en dessine déjà), bouts
  arrondis, rail et arc chacun d'un rôle du thème. Une seule couleur par arc : pas de dégradé le long de l'anneau
  (pas de canvas non plus). L'effet dégradé de la capture s'obtient en changeant de rôle par seuil (palette D).
- **Point au bout** : un petit bloc rond (`ui::block`) posé à l'angle de la valeur, repositionné quand la valeur change.
- **Anneau segmenté** : une rangée d'arcs courts (18 par jauge, environ 60 objets) : possible, mais plus lourd que
  le continu, qui reste le choix par défaut.
- **Couleurs** : rôles de `theme.h` seulement (jamais un nombre). Tout ce que montrent les palettes existe.
- **Données** : le capteur envoie déjà le texte de la valeur (« 21,5 °C », « 54 % », « 320 lx ») ; le nombre en est
  tiré (`split_value`). Il manque l'étendue de chaque jauge (10 à 30 °C, 0 à 100 %, 0 à 1000 lx) : trois paires
  d'options, et la luminosité demande une étendue large (ou une échelle logarithmique) selon la pièce.
- **Écran** : aucune zone tactile, repeint seulement quand une valeur change ; les polices sont celles de l'écran
  (VALUE ou HEADLINE pour les trois nombres, BODY pour l'unité et le nom).

## v8 : les lignes de Glance Minimal à curseur (480x480)

Suite de la v7 : on garde le design Minimal et ses lignes (icône, nom, valeur à droite, filets). La température,
l'humidité et la luminosité y deviennent des lignes à curseur, comme une barre de progression entre une valeur basse
et une valeur haute (le curseur à la place de la valeur dans l'étendue), dont la teinte change avec la valeur.

| Fichier | Contenu |
|---|---|
| `v8/planche_v8_lignes.png` | Barre de progression (sans musique, en lecture), piste à zones, ligne sur deux lignes. |
| `v8/planche_v8_couleurs.png` | Les trois grandeurs à cinq valeurs : la teinte change avec la valeur. |
| `v8/page_<style>_<état>.png` | Chaque page seule, en 480x480 exact. |
| `v8/maquettes.py` | Script qui régénère la v8 (reprend `v7/` et `v6/`). |

- **Barre de progression** : piste TRACK, remplissage d'une teinte jusqu'au curseur (rond INK). Une ligne : icône, nom,
  barre, valeur ; les autres entités gardent leur ligne.
- **Piste à zones** : la piste en segments de teinte atténuée, la zone de la valeur à pleine teinte, le curseur dessus ;
  plus proche de la capture, plus chargée.
- **Deux lignes** : le nom et la valeur au-dessus, la barre dessous entre ses bornes (« 10 » et « 30 »), sans autre
  entité : pour la page sans musique seulement.
- **Seuils proposés** : température bleu < 18, vert < 24, ambre < 28, rouge au-dessus (étendue 10 à 30 °C) ; humidité
  ambre < 30, vert < 60, ambre < 70, rouge au-dessus (0 à 100 %) ; luminosité violet < 30, bleu < 150, vert < 500,
  ambre < 800, rouge au-dessus (0 à 1000 lx).

Compatibilité avec le code (vérifiée) :

- La barre et le curseur sont des blocs ronds (`ui::block`) : environ 4 objets par ligne, repeints quand la valeur change.
- La teinte est un rôle du thème, parmi les six que le plugin connaît déjà (`Hue` : bleu = ACCENT, vert = MARK_GREEN,
  ambre = MARK_AMBER, rouge = ton ALERT, violet = MARK_PURPLE, blanc = INK), et se règle avec les règles de la ligne de
  tuile, déjà là : `Salon = mdi:sofa Salon ; < 18 #bleu ; < 24 #vert ; < 28 #ambre ; #rouge`. Pas de teinte cyan ni
  orange : les six teintes seulement.
- Les 12 options de l'étape sont toutes prises : les seuils passent donc par ces règles. Il manque seulement
  l'étendue (« 10..30 ») : une règle de plus à lire dans la ligne, sans option nouvelle.
- Pas de dégradé de plusieurs couleurs sur une barre (le LVGL du firmware n'en permet que deux couleurs,
  `LV_USE_DRAW_SW_COMPLEX_GRADIENTS` = 0) : la piste à zones juxtapose des segments, dont les bouts arrondis demandent
  un contour arrondi qui coupe (`clip_corner`), à valider au banc.
- Le nombre se lit dans la valeur du capteur (« 26,8 °C » : `number_of`) ; aucun attribut de plus côté Home Assistant.
