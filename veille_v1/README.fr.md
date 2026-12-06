# Veille

> Le panneau d'entités lit un capteur que Home Assistant construit à partir des entités choisies. Installez d'abord les
> deux fichiers du dossier `homeassistant/` (étape 1 ci-dessous).

Deux écrans de veille pour Tessera :

- **Veille : entités**, une étape à part entière de la veille : l'heure, la date et jusqu'à huit entités Home
  Assistant de tout type (capteurs, portes, lumières, prises, thermostats, volets, serrures, personnes, météo,
  lecteurs...) dans une grille adaptée à l'écran. Une entité allumée ou ouverte colore son icône en couleur d'accent ;
  fumée, fuite ou alarme déclenchée la passent en rouge.
- **Veille : Spotify**, une face de l'étape Musique : la pochette, le titre, l'artiste et l'album, une barre de
  progression, et les touches précédent, lecture/pause, suivant et volume, utilisables sans réveiller l'écran. Le logo
  Spotify s'affiche en vert pour un lecteur Spotify ; tout autre lecteur fonctionne aussi.

## Set up

1. Dans Home Assistant, copier `homeassistant/custom_templates/tessera_veille.jinja` dans le dossier
   `custom_templates` de la configuration, et `homeassistant/packages/tessera_veille.yaml` dans son dossier `packages`
   (avec `homeassistant: packages: !include_dir_named packages` dans `configuration.yaml`). Redémarrer Home Assistant
   une fois.
2. Dans Home Assistant, Paramètres, Zones, étiquettes et zones, Étiquettes : créer l'étiquette **Tessera veille** et
   la poser sur les entités à afficher (huit au plus). Pour un ordre précis, remplir plutôt la liste en tête de
   `tessera_veille.jinja`.
3. Ajouter le plugin à un écran dans Tessera. L'écran recompile une fois.
4. Dans les Réglages de l'écran, Veille : ajouter l'étape **Veille : entités** et lui choisir le capteur
   **Tessera veille** (`sensor.tessera_veille`).
5. Ouvrir l'étape **Musique en cours**, choisir le lecteur Spotify, et sous Face prendre **Veille : Spotify**. Placer
   Musique en cours avant Veille : entités : la musique s'affiche pendant la lecture, le panneau le reste du temps.

## Bon à savoir

- Un écran de veille de plugin ne lit qu'une seule entité : c'est pourquoi Home Assistant regroupe les entités dans un
  capteur, dont les attributs `labels`, `values`, `icons` et `tones` portent une ligne par entité.
- Les valeurs arrivent dans les mots et la langue de Home Assistant (« Ouvert »), les nombres arrondis au dixième.
- L'icône est celle de l'entité si le jeu d'icônes de l'écran la contient, sinon une icône selon le domaine et la
  classe d'appareil.
- Les touches de la face musique répondent sans réveiller l'écran ; un appui ailleurs le réveille. Maintenir Volume -
  coupe le son. Précédent et suivant s'affichent dès que Home Assistant signale le nouveau titre.
- L'étape Musique ne s'affiche que sur les écrans qui gèrent les images ; le panneau fonctionne sur toutes les cartes,
  CYD compris.
