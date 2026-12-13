# Glance Enriched

> La page lit un capteur que Home Assistant construit à partir des entités choisies et du lecteur Spotify. Installez
> d'abord les deux fichiers du dossier `homeassistant/` (étape 1 ci-dessous).

Une page de veille pour Tessera, **Glance Enriched**, une étape à part entière de la veille. Version 4, faite à
partir de Glance Minimal (`veille_v3/`, qui reste tel quel) : la même liste d'entités, sans fonds, et le bandeau
musique compact ; et une ligne peut porter **une barre à curseur** entre une valeur basse et une valeur haute, sur des
zones de couleur à votre choix (`design/v8`, « piste à zones ») : pour une température, une humidité, une luminosité.

![Pendant la lecture de Spotify : la météo, l'heure et la date, des barres pour la température, l'humidité et la luminosité, deux lignes simples et le bandeau musique](preview/page_lecture.png) ![Sans musique : l'heure en grand, la météo et la date dessous, quatre lignes à barre et deux lignes simples](preview/page_sans_musique.png)

*Sur une Waveshare ESP32-S3-Touch-LCD-4B (480x480) : pendant la lecture de Spotify, et sans musique.*

- **La météo**, toujours, à gauche de l'heure : une icône dans la couleur de son état et la température (avec quelques
  mots sous la grande heure, sans musique). L'entité météo qui porte l'étiquette (ou la première de Home Assistant) la donne.
- **L'heure**, toujours au centre, **et le jour et la date** à sa droite : l'heure sur deux cartes à rabat, dans la couleur de l'option **Couleur de l'heure**
  (ambre, blanc, bleu, vert, violet ou rouge).
- **Jusqu'à neuf entités Home Assistant** de tout type (capteurs, météo, lumières, portes, prises, thermostats, volets,
  serrures, personnes...), en liste : une ligne chacune, l'icône et le nom à gauche, la valeur à droite. Les entités 1 à 6 de la liste
  s'affichent toujours ; les entités 7 à 9 n'apparaissent que lorsqu'elles sont actives ou en alerte (une mise à
  jour disponible, une porte ouverte…), à la suite des six autres, les lignes un peu plus serrées. Sur la 4B, la
  hauteur en montre 7 pendant la musique, 8 avec la ligne météo, 9 sans. Une entité allumée ou ouverte colore son icône en couleur
  d'accent ; fumée, fuite ou alarme déclenchée la passent en rouge. Leurs noms et icônes sont ceux de Home Assistant, ou
  les vôtres, avec leurs couleurs, dans l'ordre de votre choix : voir [Icônes et couleurs](#icônes-et-couleurs).
- **Une barre sur une ligne**, pour une entité à valeur numérique : le curseur à la valeur entre une valeur basse et
  une valeur haute, sur des zones dont vous écrivez les couleurs et les limites (bleu au froid, vert, ambre, rouge au
  chaud), ou une barre d'une seule couleur qui se remplit jusqu'au curseur : voir [Une barre sur une ligne](#une-barre-sur-une-ligne).
- **Des couleurs au choix** pour l'heure, le jour et la date, le texte et le fond des tuiles, réglées pour toutes les
  tuiles ou tuile par tuile : voir [Icônes et couleurs](#icônes-et-couleurs).
- **Spotify**, en lecture ou en pause : un bandeau compact en bas avec la pochette, « SPOTIFY · ARTISTE » et
  les durées, le titre dessous sur deux lignes au plus, une barre de progression fine, et cinq touches utilisables sans réveiller l'écran : volume -, précédent, lecture/pause, suivant,
  volume +. Sans musique, le bandeau disparaît, l'heure passe en grands chiffres et les entités prennent le reste de
  l'écran.

Dessinée pour le Waveshare ESP32-S3-Touch-LCD-4B (480x480, `design/v1` de ce dépôt). Les autres écrans reçoivent la
même page en proportion ; sur un petit écran (CYD), le bandeau musique occupe seul l'écran pendant la lecture.

La typographie suit `design/v6` : les nombres en grand et leur unité en petit sur la même ligne de base (« 21,5 °C »),
les valeurs en blanc, les noms, le jour et les mots de la météo en petites capitales grises légèrement espacées.

## Set up

1. Dans Home Assistant, copier `homeassistant/custom_templates/tessera_veille.jinja` dans le dossier
   `custom_templates` de la configuration, et `homeassistant/packages/tessera_veille.yaml` dans son dossier `packages`
   (avec `homeassistant: packages: !include_dir_named packages` dans `configuration.yaml`). Redémarrer Home Assistant
   une fois.
2. Dans Home Assistant, Paramètres, Zones, étiquettes et zones, Étiquettes : créer l'étiquette **Tessera veille** et
   la poser sur les entités à afficher (neuf au plus). Pour un ordre précis, remplir plutôt la liste en tête de
   `tessera_veille.jinja`.
3. Le bandeau suit le premier `media_player` dont l'identifiant contient `spotify`. Pour un autre lecteur, remplir
   `lecteur` dans la macro `veille_lecteur()` de `tessera_veille.jinja`.
   Le package crée aussi l'image **Tessera veille pochette** (`image.tessera_veille_pochette`), qui recopie la
   pochette du lecteur pour que l'écran ait le droit de l'afficher. Elle télécharge la pochette auprès de Home
   Assistant lui-même, à l'adresse de la macro `veille_base_url()` en tête de `tessera_veille.jinja`, seul endroit à
   régler :
   - Home Assistant en HTTP en local, le HTTPS assuré par un proxy inverse (NGINX, Caddy, Cloudflare...) ou Nabu
     Casa, ou pas de HTTPS : `http://127.0.0.1:8123`, la valeur par défaut ;
   - Home Assistant sert lui-même le HTTPS (`ssl_certificate` dans la section `http:` de `configuration.yaml`) :
     `https://127.0.0.1:8123` (`verify_ssl: false` de l'image accepte un certificat établi pour votre nom de domaine
     et non pour 127.0.0.1) ;
   - en dernier recours, l'adresse externe, par exemple `https://ha.example.org` (dépend du DNS et du NAT en
     boucle).
4. Ajouter le plugin à un écran dans Tessera. L'écran recompile une fois.
5. Dans les Réglages de l'écran, Veille : ajouter l'étape **Glance Enriched** et lui choisir le capteur
   **Tessera veille** (`sensor.tessera_veille`).

## Icônes et couleurs

Tout se règle dans Tessera, dans les options de l'étape **Glance Enriched** (Réglages de l'écran, Veille) : rien à
changer dans Home Assistant.

### Pour toutes les tuiles : le groupe Couleurs

| Option | Choix | Par défaut |
|---|---|---|
| **Couleur de l'heure** | ambre, blanc, bleu, vert, violet, rouge | blanc |
| **Couleur du jour et de la date** | blanc, ambre, bleu, vert, violet, rouge | blanc (le jour en gris) |
| **Fond des tuiles** | gris foncé (carte), gris, teinte bleue, ambre, verte, violette ou rouge, aucun | aucun |
| **Couleur du texte des entités** (valeur et nom) | blanc, ambre, bleu, vert, violet, rouge | blanc (le nom et l'unité en gris) |

L'option **Couleurs**, hors du groupe, colore l'icône d'une entité allumée ou ouverte (accent) ou en alerte (rouge).

### Tuile par tuile, et leur ordre : la liste Tuiles

Dans le groupe **Noms, icônes et couleurs**, la liste **Tuiles, dans l'ordre** a une ligne par tuile, dans l'ordre de
l'écran (de gauche à droite, rang par rang). **Glissez les lignes pour réordonner les tuiles.** Chaque ligne s'écrit :

```text
<entité> = mdi:<icône> <nom> #<texte>/<fond>
```

- **`<entité>`** désigne l'entité par son nom dans Home Assistant, en entier, par son début ou par un mot de son
  nom, majuscules ou non (`Salon`, `requêtes dns`, `Porte`, `Core` pour « Home Assistant Core »), ou par son numéro dans l'ordre de Home Assistant (`1` à `6`, l'ordre de l'écran
  quand la liste est vide). Le nom entier l'emporte sur un début, et un début sur un mot : « Requêtes DNS » vise
  cette entité-là, même si « Requêtes DNS bloquées » existe.
- Après **`=`**, tout est facultatif : l'icône, le nom affiché, les couleurs, puis des règles de couleur selon l'état
  (plus bas). Une ligne sans `=` déplace seulement la
  tuile.
- Les entités sans ligne suivent, dans l'ordre de Home Assistant ; une ligne qui ne désigne aucune entité est
  ignorée.
- **La liste arrive préremplie** avec neuf lignes, `1 =` à `9 =` : les neuf entités dans l'ordre de Home Assistant,
  sans couleur, prêtes à être déplacées. Le numéro suit l'entité quand sa ligne change
  de place. (Le plugin ne peut pas écrire les noms de vos entités dans la liste : Tessera ne lui donne pas les entités
  de l'étiquette.)
- **Pour modifier une ligne**, l'éditeur de Tessera ne permet pas de la retoucher : la retirer (×), taper la nouvelle
  dans le champ d'ajout, puis la faire glisser à sa place. Pour revenir à la liste préremplie, retirer toutes les
  lignes et les retaper.

| Ligne | Résultat |
|---|---|
| `Salon` | la tuile Salon à cette place, sans autre changement |
| `Salon = Séjour` | le nom « Séjour » |
| `Salon = mdi:sofa Séjour` | l'icône canapé et le nom « Séjour » |
| `Salon = mdi:sofa` | l'icône canapé, le nom de Home Assistant |
| `Salon = -` | aucun nom (la valeur seule) |
| `Salon = mdi:sofa Séjour #ambre/bleu` | icône, nom, texte ambre sur fond bleu |
| `Garage = #vert` | texte vert, fond du groupe Couleurs |
| `3 = #/aucun` | la 3e entité de Home Assistant, sans fond |
| `Porte = - #rouge` | aucun nom, valeur en rouge |

Exemple, pour mettre la température en premier et les trois réseaux à la fin :

```text
Température = mdi:thermometer Salon #ambre
Requêtes DNS = mdi:dns DNS #ambre/bleu
Core = mdi:check-network-outline Core
Supervisor = mdi:check-network-outline Supervisor
OS = mdi:check-network-outline OS
```

### Couleurs selon l'état

Après les couleurs de la ligne, des **règles** séparées par `;` changent les couleurs de la tuile selon l'entité.
Chacune s'écrit `condition #texte/fond` ; la première vraie l'emporte, et elle ne remplace que ce qu'elle nomme (une
règle `#rouge` garde le fond).

| Condition | Vraie quand |
|---|---|
| `>25`, `<18`, `>=25`, `<=-2` | le nombre au début de la valeur (« 21,5 °C » vaut 21,5) dépasse le seuil |
| `actif` / `inactif` | l'entité est active (allumée, ouverte, présente, en lecture, mise à jour disponible…), ou non |
| `alerte` | l'entité est en alerte (fumée, fuite, alarme déclenchée) |
| `=Terminé` | la valeur affichée est exactement ce texte (majuscules ignorées) |

Exemples :

```text
Salon = mdi:sofa Salon #ambre ; >25 #rouge ; <18 #bleu
Humidité = ; >70 #blanc/bleu ; <30 #blanc/ambre
Core = mdi:package-up Core ; actif #blanc/rouge
Supervisor = mdi:package-up Supervisor ; actif #blanc/rouge
OS = mdi:package-up OS ; actif #blanc/rouge
Lave-linge = ; =Terminé #vert/vert
```

- Les trois lignes `update.home_assistant_…_update` (Core, Supervisor, OS) passent la tuile sur fond rouge dès
  qu'une mise à jour est disponible : une entité `update` est alors « active ».
- La couleur change dès que Home Assistant met à jour l'entité.
- Les mots anglais conviennent aussi (`active`, `inactive`, `alert`). `=texte` compare le texte que Home Assistant
  affiche dans votre langue (« Mise à jour disponible », pas `on`).
- Une ligne fait 64 caractères au plus : avec plusieurs règles, raccourcir le nom de l'entité (son début suffit) ou
  utiliser son numéro. Une règle illisible est ignorée.

### Masquer une tuile selon l'état

Une règle peut aussi **masquer** la tuile : `condition H` (ou `masquer`), à la place des couleurs. Tant que la condition
est vraie, la tuile quitte l'écran et les autres se répartissent sur sa place ; elle revient, avec les couleurs de sa
ligne, dès que la condition ne l'est plus.

```text
Core = mdi:package-up Core #blanc/rouge ; inactif H
Supervisor = mdi:package-up #blanc/rouge ; inactif H
OS = mdi:package-up OS #blanc/rouge ; inactif H
Agenda = ; =Aucun RDV H
```

- Les tuiles Core, Supervisor et OS n'apparaissent que lorsqu'une mise à jour est disponible, en blanc sur rouge
  pour attirer l'œil.
- Toutes les conditions conviennent (`inactif`, `<10`, `=Aucun RDV`…), et la première règle vraie l'emporte : une
  règle de couleur placée avant `H` peut garder la tuile visible.
- Si toutes les tuiles sont masquées, la zone reste vide, sans message.

- **Icônes** : les 359 du jeu de Tessera, dessinées avec leur nom dans
  [la liste des icônes](https://github.com/maxTool/tessera_plugin/blob/main/docs/ICONES.md). Le préfixe `mdi:` est
  obligatoire dans ce champ ; une icône hors de la liste garde celle de l'entité.
- **Couleurs du texte** : blanc, ambre, bleu, vert, violet, rouge. **Fonds** : carte, gris, bleu, ambre, vert, violet,
  rouge, aucun. Les mots anglais conviennent aussi (white, amber, blue, green, purple, red ; card, grey, none), en
  majuscules ou non. Exemple : `mdi:sofa Salon #blanc/vert`.
- Le `#` vient en dernier, précédé d'une espace ; un `#` au milieu d'un nom (« Chambre #2 ») fait partie du nom.
- Une alerte garde sa valeur en rouge, et l'icône sa couleur d'état, quelle que soit la couleur choisie.

### Une barre sur une ligne

Une ligne de la liste **Tuiles** peut finir par une **échelle**, après un `;` : la ligne de l'écran montre alors une
barre entre son nom et sa valeur, le curseur à la valeur. Écrivez la valeur basse, puis la couleur de chaque zone et la
valeur où elle finit ; la dernière zone finit à la valeur haute.

```text
Salon = ; 10 bleu 18 vert 24 ambre 28 rouge 30
Humidité = ; 0 ambre 30 vert 60 ambre 70 rouge 100
Luminosité = #ambre ; 0..1000
```

- **Salon** : bleu de 10 à 18 °C, vert jusqu'à 24, ambre jusqu'à 28, rouge jusqu'à 30. **Humidité** : ambre quand
  l'air est sec (sous 30 %), vert jusqu'à 60, ambre jusqu'à 70, rouge au-dessus.
- **Luminosité** : `bas..haut` donne une barre d'**une seule couleur**, celle de la ligne (`#ambre` ; bleu sans
  couleur), qui se remplit jusqu'au curseur, sans zones.
- La zone de la valeur s'affiche en pleine teinte, les autres atténuées, et l'icône de la ligne prend sa couleur. Une
  valeur hors de l'échelle tient le curseur à son bout, dans la première ou la dernière zone.
- Couleurs : blanc, ambre, bleu, vert, violet, rouge (ou white, amber, blue, green, purple, red), en majuscules ou
  non ; cinq zones au plus, les limites en montant. Une échelle illisible (une couleur inconnue, une limite qui
  descend) laisse la ligne sans barre.
- Une ligne fait 64 caractères au plus : l'échelle est courte exprès. L'icône et le nom restent possibles avant elle
  (`Salon = mdi:sofa Séjour ; 10 bleu 18 vert 24 ambre 28 rouge 30`). Dans une ligne à barre, le texte reste blanc et
  l'icône prend la couleur de la zone : une couleur de texte écrite dans la ligne ou par une règle cède la place aux
  zones ; un fond et une règle `H` (masquer) fonctionnent toujours.
- Les barres des lignes partagent leurs colonnes : elles commencent après le nom le plus large et finissent avant la
  valeur la plus large.
- La valeur doit commencer par un nombre (`21,5 °C`, `54 %`, `320 lx`) ; une valeur sans nombre garde sa ligne sans
  barre.

### Lisibilité

Ce sont des couleurs du thème de Tessera, sombres derrière un texte clair, et non un sélecteur de couleur libre : un
plugin ne peut pas écrire une couleur à lui. Le texte blanc reste très lisible sur tous les fonds ; les accords les
moins lisibles sont le violet et le rouge sur une teinte bleue, ambre ou verte, et le bleu sur une teinte ambre.
Les teintes verte, violette et rouge sont les couleurs vives du thème à 30 % sur l'écran noir (le thème n'a pas de
teinte sombre de ces couleurs).

## Bon à savoir

- Un **calendrier** (`calendar.*`) qui porte l'étiquette montre son prochain événement sur deux lignes : le jour et
  l'heure en haut (« 16:00 » aujourd'hui, « Demain 16:00 », « mer. 9 16:00 », le jour seul pour une journée
  entière), son texte en dessous ; « Aucun RDV » sans événement. Pas besoin d'un capteur à part.

- Un écran de veille de plugin ne lit qu'une seule entité : c'est pourquoi Home Assistant regroupe tout dans un
  capteur. Ses attributs `labels`, `values`, `icons` et `tones` portent une ligne par entité, `player` et les
  attributs `media_*` le lecteur Spotify.
- Les valeurs arrivent dans les mots et la langue de Home Assistant (« Ouvert »), les nombres arrondis au dixième.
- L'icône est celle de l'entité si le jeu d'icônes de l'écran la contient, sinon une icône selon le domaine et la
  classe d'appareil.
- Les touches répondent sans réveiller l'écran ; un appui ailleurs le réveille. Maintenir Volume - coupe le son.
  Lecture/pause change d'aspect dès que Home Assistant signale le nouvel état, un instant après l'appui.
- La pochette : une étape propre ne peut afficher que les images de Home Assistant liées à son entité, et la
  pochette Spotify (`/api/media_player_proxy/...`) n'en fait pas partie. L'image `image.tessera_veille_pochette` la
  recopie, et le capteur envoie le jeton d'accès de cette image en deux moitiés (`cover_a`, `cover_b` : un attribut
  est coupé à 48 caractères en route vers l'écran). Le jeton de l'image change toutes les 5 minutes environ : l'écran
  retélécharge alors la même pochette. Sans pochette (aucun lecteur, une radio, un écran sans images comme la CYD),
  l'emplacement affiche le symbole de la musique.
- Pour vérifier la pochette dans Home Assistant : Outils de développement, États. `image.tessera_veille_pochette`
  montre la pochette pendant la lecture ; `sensor.tessera_veille` a `cover_a` et `cover_b` remplis (32 caractères
  chacun) en lecture ou en pause, vides sinon.
- Mise à jour depuis 0.1.0 : recopier les deux fichiers de `homeassistant/`, puis remplacer les étapes Veille :
  entités et Musique en cours (face Veille : Spotify) par la seule étape Glance Enriched.
