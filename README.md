# tessera_plugin

Plugins d'écran de veille pour [Tessera](https://github.com/MaxGramser/homeassistant_espscreen), les écrans tactiles
ESP32 pour Home Assistant. Objectif : dépasser les limites des faces d'horloge existantes (Ora, Flip clock) en
affichant **n'importe quelle entité** en veille, et **le titre Spotify en cours avec ses commandes**.

Chaque sous-dossier est une version autonome du plugin :

| Dossier | Rôle |
|---|---|
| [`veille_v1/`](veille_v1/) | Version 0.1 : deux écrans de veille, **Veille : entités** (jusqu'à 8 entités de tout type, heure et date) et **Veille : Spotify** (pochette, titre, progression, touches précédent / lecture / suivant / volume) |

## Architecture

```
Home Assistant                                 Tessera (app)                Écran ESP32
┌──────────────────────────────┐              ┌───────────────┐            ┌──────────────────────────┐
│ Entités étiquetées           │              │ Étape de      │            │ Plugin « veille »        │
│ « Tessera veille »           │──template──▶ │ veille        │──message──▶│  PanelSaver   (step own) │
│  sensor.*, light.*, ...      │  sensor.     │ (step own)    │   ≤ 2,6 Ko │  grille d'entités        │
│                              │  tessera_    │               │            │                          │
│ media_player.spotify_*       │  veille      │ Étape Musique │──contrat──▶│  SpotifySaver (face      │
│                              │◀─actions─────│ (media)       │   media    │  media) + touches        │
└──────────────────────────────┘              └───────────────┘            └──────────────────────────┘
```

- **Contrainte de l'API Tessera** : un écran de veille de plugin ne lit qu'**une seule** entité. Le package Home
  Assistant fourni (`veille_v1/homeassistant/`) regroupe donc toutes les entités choisies dans un capteur unique
  (`sensor.tessera_veille`), dont les attributs portent noms, valeurs, icônes et tons.
- **Spotify** : face de l'étape Musique de Tessera ; les touches fonctionnent sans réveiller l'écran
  (`ui::takes_taps`), lecture/pause et sourdine via `tessera::wish()` (affichage immédiat), précédent/suivant/volume
  via les actions `media_player.*`.

## Installation sur un écran

Le plugin se trouve dans un sous-dossier : dans Tessera, onglet **Plugins**, ajouter le lien
`https://github.com/maxTool/tessera_plugin/tree/main/veille_v1`, puis suivre la section *Set up* de
[`veille_v1/README.fr.md`](veille_v1/README.fr.md).

> Toutes les versions gardent l'identifiant de plugin `veille` (un identifiant ne change jamais : les écrans et les
> réglages de veille le référencent). N'installer qu'**un seul** dossier de version à la fois sur un même Tessera.

## Développement

Outils et règles : dépôt [tessera-plugins](https://github.com/MaxGramser/tessera-plugins), à cloner à côté de celui-ci
(voir [`AGENTS.md`](AGENTS.md)).

```bash
python3 ../tessera-plugins/tools/check.py veille_v1
```

```bash
c++ -std=c++17 -Wall -Wextra -I veille_v1/components veille_v1/tests/test_logic.cpp -o /tmp/veille_test && /tmp/veille_test
```

## Compilation via GitHub Actions

- [`check.yml`](.github/workflows/check.yml) : à chaque push, tests unitaires et validateur officiel `check.py`.
- [`build.yml`](.github/workflows/build.yml) : à chaque push et chaque lundi, compilation d'un firmware Tessera complet
  avec le plugin, pour la CYD (ESP32), la Waveshare ESP32-S3-Touch-LCD-4B et la Guition 10,1" (ESP32-P4), contre la
  dernière release de Tessera.
