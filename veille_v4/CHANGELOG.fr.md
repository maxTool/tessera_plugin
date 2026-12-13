# Journal des modifications

## 0.5.0
- Version 4, un plugin à part entière : **Glance Enriched** (`glance_enriched`), fait à partir de Glance Minimal 0.4.4
  (veille_v3), qui reste tel quel. Un écran peut avoir les deux ; ils lisent le même capteur Home Assistant.
- Une ligne de la liste peut porter une barre entre son nom et sa valeur (design/v8, « piste à zones ») : un curseur à
  la valeur entre une valeur basse et une valeur haute, sur des zones de couleur. Son échelle s'écrit après un `;`
  dans la ligne de la tuile : la valeur basse, puis la couleur de chaque zone et sa fin,
  `Salon = ; 10 bleu 18 vert 24 ambre 28 rouge 30` ; ou une seule couleur qui se remplit jusqu'au curseur,
  `Lumière = #ambre ; 0..1000`. La zone de la valeur s'affiche en pleine teinte, les autres atténuées ; l'icône prend
  sa couleur. Six couleurs (blanc, ambre, bleu, vert, violet, rouge), cinq zones au plus.

## 0.4.4
- Typographie de design/v6 : dans chaque ligne, le nombre en grand et son unité en petit (« 21,5 » et « °C ») sur la
  même ligne de base, comme la température de la météo ; les noms, le jour, les mots de la météo et le badge du
  bandeau en petites capitales légèrement espacées, en gris ; la date en blanc.
- Chaque ligne s'aligne sur sa ligne de base : le nom et la valeur d'une ligne, la météo, le jour et la date sous la
  grande heure.
- Le bandeau musique : « SPOTIFY · ARTISTE » sur sa première ligne, le titre dessous sur deux lignes au plus au lieu
  d'une ligne coupée de points.

## 0.4.3
- Jusqu'à neuf entités au lieu de six. Les six premières de la liste s'affichent comme avant ; les entités 7 à 9
  n'apparaissent que lorsqu'elles sont actives ou en alerte (une mise à jour disponible, une porte ouverte), à la
  suite des six autres, autant que la hauteur le permet (sur la 4B : 7 pendant la musique, 8 avec la météo, 9 sans).
  La liste **Tuiles, dans l'ordre** prend neuf lignes : y placer en 7 à 9 les entités qui ne doivent se montrer
  qu'en cas de besoin.
- Recopier `tessera_veille.jinja` dans Home Assistant (il envoie maintenant neuf entités), en gardant vos réglages.

## 0.4.2
- Masquer une tuile selon l'état : une règle `; condition H` dans la ligne de la tuile, par exemple
  `Core = mdi:package-up Core #blanc/rouge ; inactif H` : la tuile n'apparaît que lorsqu'une mise à jour est
  disponible, et les autres prennent sa place le reste du temps. Rien à changer dans Home Assistant.

## 0.4.1
- Nouveau nom et nouvel identifiant : **Glance Minimal** (`glance_enriched`), au lieu de Veille (`veille`), identifiant que partageaient
  veille_v2 et veille_v3. Ce sont désormais deux plugins qu'un écran peut avoir côte à côte. Tessera y voit un nouveau
  plugin : retirer Veille de l'écran, ajouter Glance Minimal par son lien, remettre l'étape **Glance Minimal** dans la veille et
  refaire ses options. Rien à changer dans Home Assistant (le capteur garde son nom).

## 0.4.0
- Version 3, l'allure « Minimal » de design/v5 (piste D), à côté de la version 2 : les entités en liste, une ligne
  chacune (icône, nom, valeur à droite, un filet entre deux lignes), toutes les valeurs à la même taille ; pas de fond
  de tuile par défaut ; l'heure, la date et le texte en blanc par défaut.
- Un bandeau musique compact : « Spotify » et les durées (« 47:28 / 1:50:25 ») sur sa première ligne, le titre puis
  l'artiste dessous, une barre fine, les touches ; un long titre de podcast ne fait plus disparaître l'artiste.
- La liste **Tuiles, dans l'ordre** arrive préremplie de `1 =` à `6 =`, sans couleur.

## 0.3.1
- Les valeurs des tuiles étroites prennent la plus grande police qui tient, comme les larges (plus de petites valeurs
  dans des tuiles hautes), et les tuiles d'un même rang partagent la même taille de valeur.
- Un calendrier qui porte l'étiquette montre son prochain événement sur deux lignes : le jour et l'heure en haut
  (« 16:00 » aujourd'hui, « Demain 16:00 », « mer. 9 16:00 »), son texte en dessous. Recopier
  `homeassistant/custom_templates/tessera_veille.jinja`.

## 0.3.0
- Des couleurs selon l'état : à la fin de la ligne d'une tuile, des règles `; condition #texte/fond`, la première vraie
  l'emportant. Conditions : un seuil sur la valeur (`>25`, `<18`, `>=`, `<=`), `actif`, `inactif`, `alerte`, ou un
  texte exact (`=Terminé`). Par exemple `Salon = #ambre ; >25 #rouge ; <18 #bleu`, ou `Core = ; actif #blanc/rouge`
  pour une mise à jour disponible. Rien à changer dans Home Assistant.

## 0.2.9
- La liste **Tuiles, dans l'ordre** arrive préremplie : `1 = #amber/blue` à `6 = #amber/blue`, les six entités dans
  l'ordre de Home Assistant, texte ambre sur fond bleu, à déplacer tout de suite. Une liste déjà remplie à la main
  reste telle quelle.

## 0.2.8
- Les tuiles se réordonnent dans Tessera : les six champs **Entité 1** à **Entité 6** deviennent une seule liste
  **Tuiles, dans l'ordre**, dont on glisse les lignes. Chaque ligne nomme l'entité (son nom Home Assistant, son début
  ou son numéro), puis après `=` son icône, son nom et ses couleurs : « Salon = mdi:sofa Séjour #ambre/bleu ».
- À refaire après la mise à jour : les anciens champs Entité 1 à 6 ne sont plus lus ; recopier leurs réglages dans la
  liste, une ligne par tuile.

## 0.2.7
- Trois fonds de tuile de plus : teinte verte, violette et rouge, dans l'option **Fond des tuiles** et à la fin du
  champ d'une tuile (« #blanc/vert », « #/violet », « #ambre/rouge »). Avant, ces mots ne changeaient rien au fond.

## 0.2.6
- Des couleurs par tuile, sans toucher à Home Assistant : à la fin du champ de la tuile dans **Noms, icônes et
  couleurs**, « #ambre/bleu » (texte puis fond), « #vert » (texte seul) ou « #/aucun » (fond seul). Sans couleur, le
  groupe Couleurs de l'étape s'applique, comme avant.
- La pochette est cherchée par défaut à `http://127.0.0.1:8123` (Home Assistant en HTTP en local, le cas le plus
  courant, proxy inverse ou Nabu Casa compris) : macro `veille_base_url()` de `tessera_veille.jinja`. Si Home
  Assistant sert lui-même le HTTPS, y remettre `https://127.0.0.1:8123`.

## 0.2.5
- Un groupe **Couleurs** dans les options de Veille : page : la **Couleur de l'heure** (déjà là), la **Couleur du jour
  et de la date**, le **Fond des tuiles** (gris foncé, gris, teinte bleue, teinte ambre ou aucun) et la **Couleur du texte des entités** (blanc,
  ambre, bleu, vert, violet ou rouge). Les valeurs par défaut gardent la page telle qu'elle était. Rien à changer dans
  Home Assistant.
- L'option **Touches de volume** disparaît (un écran de veille a 12 options au plus) : volume - et + s'affichent dès
  que le lecteur permet de régler le volume.

## 0.2.4
- L'heure toujours au centre, avec la musique aussi : la météo à sa gauche (l'icône au-dessus de la température), le
  jour et la date à sa droite. Sans musique, sous la grande heure, la météo à gauche et la date à droite d'une même
  ligne. Recopier les deux fichiers de `homeassistant/` : `weather` transporte aussi l'humidité et le vent, pour plus
  tard.
- Des icônes à vous pour les entités : écrire une icône du jeu de Tessera devant le nom dans **Noms et icônes**
  (« mdi:sofa Salon », ou « mdi:sofa » seul pour garder le nom de Home Assistant). L'icône qu'une entité a dans Home
  Assistant fonctionne aussi pour toutes les icônes du jeu.
- Une tuile basse prend une valeur plus petite, pour que la valeur et son nom tiennent toujours dans sa hauteur.

## 0.2.3
- La météo toujours visible, avec ou sans musique, sur une ligne à côté de l'heure : son icône dans la couleur de son
  état (ambre pour le soleil et l'orage, violet pour la nuit claire, bleu pour la pluie, blanc pour les nuages, la
  neige et le vent, rouge pour l'exceptionnel), la température et quelques mots. Une entité météo ne prend plus une des
  six places. Recopier les deux fichiers de `homeassistant/` : le capteur envoie le nouvel attribut `weather`.
- Les tuiles suivent le nombre d'entités : un, deux ou trois rangs, chacun sur toute la largeur (cinq : trois, puis
  deux plus larges), aux proportions qui conviennent à leur nombre.

## 0.2.2
- Des noms à vous pour les entités, dans les options de l'écran de veille : **Noms des entités** affiche ou masque tous
  les noms sous les valeurs, et sous **Noms personnalisés** chaque entité (1 à 6, dans leur ordre à l'écran) prend un
  nom de votre choix, ou un tiret (-) pour aucun. Un champ vide garde le nom de Home Assistant. Une valeur sans nom se
  place au milieu de sa cellule.
- Une marge de 1 mm au bord de l'écran au lieu de 5 : le minimum pour que tout reste sur la dalle pendant que l'écran
  décale la veille contre le marquage. Plus de place pour l'heure, les entités et le bandeau.

## 0.2.1
- L'heure s'affiche sur deux cartes à rabat, comme l'horloge à cartes de Tessera : les heures et les minutes chacune
  sur sa carte, une charnière en travers et un point entre elles qui clignote avec les secondes. En grand au centre
  sans musique, en haut à gauche avec.
- Nouvelle option **Couleur de l'heure** : ambre (par défaut), blanc, bleu, vert, violet ou rouge, le plus doux la
  nuit.

## 0.2.0
- Une seule page de veille au lieu de deux : l'heure et la date, jusqu'à six entités et, pendant la lecture ou la
  pause de Spotify, un bandeau en bas avec le titre et l'artiste, la progression et les touches volume -, précédent,
  lecture/pause, suivant et volume +, utilisables sans réveiller l'écran. Sans musique, l'heure passe en grands
  chiffres et les entités prennent le reste de l'écran. Dessinée pour le Waveshare ESP32-S3-Touch-LCD-4B (480x480) ;
  les autres écrans reçoivent la même page en proportion.
- Les écrans Veille : Spotify et Veille : entités sont remplacés par l'étape **Veille : page**.
- Le capteur de `homeassistant/` suit aussi le lecteur Spotify (`player` et les attributs `media_*`) : recopier les
  deux fichiers. Six entités au plus.
- La pochette du titre, par la nouvelle image `image.tessera_veille_pochette` du package (README, « Set up ») : une
  étape propre ne peut afficher que les images de Home Assistant. Sans pochette, le symbole de la musique.

## 0.1.0
- Première version : deux écrans de veille. Veille : entités affiche l'heure, la date et jusqu'à huit entités Home
  Assistant de tout type, regroupées par le capteur de `homeassistant/packages/tessera_veille.yaml`. Veille : Spotify
  est une face de l'étape Musique avec pochette, progression et touches précédent, lecture, suivant et volume.
- Avant l'ajout : installer les deux fichiers de `homeassistant/` et étiqueter les entités (README, « Set up »).
