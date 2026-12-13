# tessera_plugin

Plugins d'écran de veille pour [Tessera](https://github.com/MaxGramser/homeassistant_espscreen), les écrans tactiles
ESP32 pour Home Assistant. Objectif : dépasser les limites des faces d'horloge existantes (Ora, Flip clock) en
affichant **n'importe quelle entité** en veille, et **le titre Spotify en cours avec ses commandes**.

Chaque sous-dossier est un plugin autonome :

| Dossier | Plugin (identifiant) | Rôle |
|---|---|---|
| [`veille_v1/`](veille_v1/) | Veille (`veille`) | Version 0.1 : deux écrans de veille, **Veille : entités** (jusqu'à 8 entités de tout type, heure et date) et **Veille : Spotify** (pochette, titre, progression, touches précédent / lecture / suivant / volume) |
| [`veille_v2/`](veille_v2/) | **Glance Screensaver** (`glance_screensaver`) | **Une seule page** : heure et date, jusqu'à 6 entités, et pendant la lecture Spotify un bandeau pochette, titre · artiste, progression et touches volume - / précédent / lecture / suivant / volume +. Design piste A « Bandeau » ([`design/v1/`](design/v1/)) pour la Waveshare ESP32-S3-Touch-LCD-4B |
| [`veille_v3/`](veille_v3/) | **Glance Minimal** (`glance_minimal`) | La même page dans l'allure « Minimal » ([`design/v5/`](design/v5/)) : entités en liste, bandeau musique compact, texte blanc sans fond par défaut |
| [`veille_v4/`](veille_v4/) | **Glance Enriched** (`glance_enriched`) | Glance Minimal enrichi ([`design/v8/`](design/v8/)) : une ligne peut porter une barre à curseur entre une valeur basse et une valeur haute, sur des zones de couleur choisies (température, humidité, luminosité) |

## Architecture (v2)

```
Home Assistant                                 Tessera (app)                Écran ESP32
┌──────────────────────────────┐              ┌───────────────┐            ┌──────────────────────────┐
│ Entités étiquetées           │              │ Étape de      │            │ Glance Screensaver       │
│ « Tessera veille »           │──template──▶ │ veille        │──message──▶│  PageSaver (step own)    │
│  sensor.*, light.*, ...      │  sensor.     │ (step own)    │            │  heure, entités,         │
│ media_player.spotify_*       │  tessera_    │               │            │  bandeau Spotify         │
│                              │  veille      │               │            │  + touches               │
│                              │◀─actions media_player.* ─────────────────────────────────────────────│
└──────────────────────────────┘              └───────────────┘            └──────────────────────────┘
```

- **Contrainte de l'API Tessera** : un écran de veille de plugin ne lit qu'**une seule** entité. Le package Home
  Assistant fourni (`veille_v2/homeassistant/`) regroupe donc tout dans un capteur unique (`sensor.tessera_veille`) :
  les entités choisies dans `labels`, `values`, `icons` et `tones`, et le lecteur Spotify dans `player` et les
  attributs `media_*`.
- **Spotify** : les touches fonctionnent sans réveiller l'écran (`ui::takes_taps`) ; lecture/pause et sourdine via
  `tessera::wish()`, précédent/suivant/volume via les actions `media_player.*`.
- **Pochette** : une étape propre ne peut afficher que les images de Home Assistant liées à son entité, et
  l'adresse du lecteur Spotify (`/api/media_player_proxy/...`) n'en fait pas partie. Le package crée donc une image de
  modèle `image.tessera_veille_pochette` qui recopie la pochette (servie sous `/api/image_proxy/`, adresse permise) ;
  le capteur envoie son jeton en deux moitiés (`cover_a`, `cover_b`, un attribut étant coupé à 48 caractères) et le
  plugin reconstruit l'adresse, avec une marque du titre pour qu'elle change à chaque morceau.

## Installation sur un écran

Chaque plugin se trouve dans un sous-dossier : dans Tessera, onglet **Plugins**, ajouter son lien, puis suivre la
section *Set up* de son README :

| Plugin | Lien | Mode d'emploi |
|---|---|---|
| Glance Screensaver | `https://github.com/maxTool/tessera_plugin/tree/main/veille_v2` | [`veille_v2/README.fr.md`](veille_v2/README.fr.md) |
| Glance Minimal | `https://github.com/maxTool/tessera_plugin/tree/main/veille_v3` | [`veille_v3/README.fr.md`](veille_v3/README.fr.md) |
| Glance Enriched | `https://github.com/maxTool/tessera_plugin/tree/main/veille_v4` | [`veille_v4/README.fr.md`](veille_v4/README.fr.md) |

Pour tester une branche avant sa fusion dans `main`, choisir **Tester une branche** et la nommer.

> Glance Screensaver, Glance Minimal et Glance Enriched ont chacun leur identifiant (`glance_screensaver`,
> `glance_minimal`, `glance_enriched`) : un écran peut les avoir côte à côte. Ils s'appelaient tous deux Veille (`veille`) jusqu'aux versions 0.3.1 et 0.4.0 ; Tessera voit
> les nouveaux comme d'autres plugins : retirer Veille de l'écran, ajouter le nouveau et refaire les options de son
> étape de veille. Un identifiant ne change plus ensuite : les écrans et les réglages de veille le référencent.

## Icônes

[`docs/ICONES.md`](docs/ICONES.md) montre les 359 icônes que l'écran sait afficher, dessinées avec leur nom, par
famille : celles à écrire dans les options **Noms, icônes et couleurs** de Glance Screensaver et Glance Minimal (`Salon = mdi:sofa Séjour #ambre`). Le mode d'emploi des icônes et des couleurs est dans [`veille_v2/README.fr.md`](veille_v2/README.fr.md#icônes-et-couleurs).

## Mes réglages

[`docs/MES_REGLAGES.md`](docs/MES_REGLAGES.md) garde les listes **Tuiles** de mon écran, pour Glance Screensaver et
Glance Minimal, une ligne par bloc à copier.

## Développement

Outils et règles : dépôt [tessera-plugins](https://github.com/MaxGramser/tessera-plugins), à cloner à côté de celui-ci
(voir [`AGENTS.md`](AGENTS.md)).

```bash
python3 ../tessera-plugins/tools/check.py veille_v2
```

```bash
c++ -std=c++17 -Wall -Wextra -I veille_v2/components veille_v2/tests/test_logic.cpp -o /tmp/veille_test && /tmp/veille_test
```

## Compilation via GitHub Actions

- [`check.yml`](.github/workflows/check.yml) : à chaque push, tests unitaires et validateur officiel `check.py`, pour
  chaque dossier de version.
- [`build.yml`](.github/workflows/build.yml) : à chaque push et chaque lundi, compilation d'un firmware Tessera complet
  avec le plugin, contre la dernière release de Tessera : `veille_v1` pour la CYD (ESP32), la Waveshare
  ESP32-S3-Touch-LCD-4B et la Guition 10,1" (ESP32-P4) ; `veille_v2` pour la Waveshare 4B seule, l'écran pour lequel
  elle est dessinée.
