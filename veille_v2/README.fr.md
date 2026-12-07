# Veille

> La page lit un capteur que Home Assistant construit à partir des entités choisies et du lecteur Spotify. Installez
> d'abord les deux fichiers du dossier `homeassistant/` (étape 1 ci-dessous).

Une page de veille pour Tessera, **Veille : page**, une étape à part entière de la veille :

![Pendant la lecture de Spotify : la météo, l'heure et la date, cinq entités et le bandeau musique](preview/page_lecture.png) ![Sans musique : l'heure en grand, la météo et la date dessous, six entités](preview/page_sans_musique.png)

*Sur une Waveshare ESP32-S3-Touch-LCD-4B (480x480) : pendant la lecture de Spotify, et sans musique.*

- **La météo**, toujours, à gauche de l'heure : une icône dans la couleur de son état et la température (avec quelques
  mots sous la grande heure, sans musique). L'entité météo qui porte l'étiquette (ou la première de Home Assistant) la donne.
- **L'heure**, toujours au centre, **et le jour et la date** à sa droite : l'heure sur deux cartes à rabat, dans la couleur de l'option **Couleur de l'heure**
  (ambre, blanc, bleu, vert, violet ou rouge).
- **Jusqu'à six entités Home Assistant** de tout type (capteurs, météo, lumières, portes, prises, thermostats, volets,
  serrures, personnes...), sur deux rangs de trois. Une entité allumée ou ouverte colore son icône en couleur
  d'accent ; fumée, fuite ou alarme déclenchée la passent en rouge. Leurs noms et icônes sont ceux de Home Assistant, ou
  les vôtres (options **Noms des entités** et **Noms et icônes** : « mdi:sofa Salon », « mdi:sofa », « Salon », ou
  « - » pour aucun nom). Les icônes sont celles du jeu de Tessera, 359 icônes Material Design, dessinées avec
  leur nom dans [la liste des icônes](https://github.com/maxTool/tessera_plugin/blob/main/docs/ICONES.md) ; une autre icône garde celle de l'entité.
- **Couleurs**, dans le groupe du même nom : **Couleur de l'heure** ; **Couleur du jour et de la date** (à côté de
  l'heure et sous la grande heure ; blanc, le défaut, avec la date en gris) ; **Fond des tuiles** (gris foncé, le défaut ; gris ;
  teinte bleue ; teinte ambre ; aucun, le texte directement sur l'écran noir) ; **Couleur du texte des entités**, pour
  la valeur et le nom (blanc, le défaut, avec le nom en gris ; ambre, bleu, vert, violet ou rouge). Ce sont des
  couleurs du thème de Tessera, sombres derrière un texte clair, et non un sélecteur de couleur libre : un plugin ne
  peut pas écrire une couleur à lui. Les tons d'état des icônes (actif, alerte) et la valeur rouge d'une alerte ne
  changent pas. Les accords les moins lisibles sont le violet et le rouge sur une teinte bleue ou ambre.
- **Des couleurs par entité**, selon son état si besoin : dans Home Assistant, la macro `veille_couleur()` de
  `tessera_veille.jinja` rend pour chaque entité « texte/fond » (texte : blanc, ambre, bleu, vert, violet, rouge ; fond :
  carte, gris, bleu, ambre, aucun). Par exemple :
  ```jinja
  {%- if id == 'sensor.salon_temperature' -%}{{ 'rouge' if s | float(0) > 25 else '' }}
  {%- elif id == 'light.salon' -%}{{ 'ambre/ambre' if s == 'on' else '' }}
  {%- elif id == 'binary_sensor.porte_entree' -%}{{ 'rouge/ambre' if s == 'on' else 'vert' }}
  {%- endif -%}
  ```
  Une entité sans couleur garde celles du groupe Couleurs. Le capteur les transmet dans l'attribut `tones`
  (« on|amber|blue ») ; recharger les modèles personnalisés après chaque changement.
- **Spotify**, en lecture ou en pause : un bandeau en bas avec la pochette, le titre et l'artiste, une barre de progression entre
  les deux durées, et cinq touches utilisables sans réveiller l'écran : volume -, précédent, lecture/pause, suivant,
  volume +. Sans musique, le bandeau disparaît, l'heure passe en grands chiffres et les entités prennent le reste de
  l'écran.

Dessinée pour le Waveshare ESP32-S3-Touch-LCD-4B (480x480, `design/v1` de ce dépôt). Les autres écrans reçoivent la
même page en proportion ; sur un petit écran (CYD), le bandeau musique occupe seul l'écran pendant la lecture.

## Set up

1. Dans Home Assistant, copier `homeassistant/custom_templates/tessera_veille.jinja` dans le dossier
   `custom_templates` de la configuration, et `homeassistant/packages/tessera_veille.yaml` dans son dossier `packages`
   (avec `homeassistant: packages: !include_dir_named packages` dans `configuration.yaml`). Redémarrer Home Assistant
   une fois.
2. Dans Home Assistant, Paramètres, Zones, étiquettes et zones, Étiquettes : créer l'étiquette **Tessera veille** et
   la poser sur les entités à afficher (six au plus). Pour un ordre précis, remplir plutôt la liste en tête de
   `tessera_veille.jinja`.
3. Le bandeau suit le premier `media_player` dont l'identifiant contient `spotify`. Pour un autre lecteur, remplir
   `lecteur` dans la macro `veille_lecteur()` de `tessera_veille.jinja`.
   Le package crée aussi l'image **Tessera veille pochette** (`image.tessera_veille_pochette`), qui recopie la
   pochette du lecteur pour que l'écran ait le droit de l'afficher. Elle télécharge la pochette auprès de Home
   Assistant lui-même, à l'adresse de la macro `veille_base_url()` en tête de `tessera_veille.jinja`, seul endroit à
   régler :
   - Home Assistant sert lui-même le HTTPS (`ssl_certificate` dans la section `http:` de `configuration.yaml`) :
     `https://127.0.0.1:8123`, la valeur par défaut (`verify_ssl: false` de l'image accepte un certificat établi pour
     votre nom de domaine et non pour 127.0.0.1) ;
   - HTTPS assuré par un proxy inverse (NGINX, Caddy, Cloudflare...) ou Nabu Casa, Home Assistant en HTTP en local :
     `http://127.0.0.1:8123` ;
   - en dernier recours, l'adresse externe, par exemple `https://ha.example.org` (dépend du DNS et du NAT en
     boucle).
4. Ajouter le plugin à un écran dans Tessera. L'écran recompile une fois.
5. Dans les Réglages de l'écran, Veille : ajouter l'étape **Veille : page** et lui choisir le capteur
   **Tessera veille** (`sensor.tessera_veille`).

## Bon à savoir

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
  entités et Musique en cours (face Veille : Spotify) par la seule étape Veille : page.
