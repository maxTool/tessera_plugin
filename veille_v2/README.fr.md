# Veille

> La page lit un capteur que Home Assistant construit à partir des entités choisies et du lecteur Spotify. Installez
> d'abord les deux fichiers du dossier `homeassistant/` (étape 1 ci-dessous).

Une page de veille pour Tessera, **Veille : page**, une étape à part entière de la veille :

- **L'heure et la date**, en haut.
- **Jusqu'à six entités Home Assistant** de tout type (capteurs, météo, lumières, portes, prises, thermostats, volets,
  serrures, personnes...), sur deux rangs de trois. Une entité allumée ou ouverte colore son icône en couleur
  d'accent ; fumée, fuite ou alarme déclenchée la passent en rouge.
- **Spotify**, en lecture ou en pause : un bandeau en bas avec le titre et l'artiste, une barre de progression entre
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
- Pas encore de pochette : dans Tessera 0.4.113, une étape propre ne peut pas suivre la pochette d'un lecteur ; son
  emplacement affiche le symbole de la musique.
- Mise à jour depuis 0.1.0 : recopier les deux fichiers de `homeassistant/`, puis remplacer les étapes Veille :
  entités et Musique en cours (face Veille : Spotify) par la seule étape Veille : page.
