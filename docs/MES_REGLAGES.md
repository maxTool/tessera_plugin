# Mes réglages

Les listes **Tuiles, dans l'ordre** de mon écran, à ressaisir dans Tessera : Réglages de l'écran, Veille, étape
**Glance Screensaver** ou **Glance Minimal**, groupe **Noms, icônes et couleurs**.

- Ajouter les lignes **dans l'ordre ci-dessous** : c'est l'ordre des tuiles à l'écran (de gauche à droite, rang par
  rang ; de haut en bas pour Glance Minimal). Chaque ligne a son propre bloc, avec son bouton de copie sur GitHub.
- Le numéro en tête de ligne est celui de l'entité dans l'ordre de Home Assistant : les entités qui portent l'étiquette
  « Tessera veille », triées par identifiant. Poser l'étiquette sur une nouvelle entité, ou la retirer, peut décaler
  les numéros.
- L'écriture des lignes : section « Icônes et couleurs » de [`veille_v2/README.fr.md`](../veille_v2/README.fr.md#icônes-et-couleurs).

## Glance Screensaver

Température :

```text
5 = - #green/green ; >25 #rouge/rouge ; <19 #bleu/bleu
```

Humidité :

```text
4 = - #blue/bleu ; >60 #rouge/rouge
```

Luminosité :

```text
3 = mdi:sun-wireless - #amber/amber
```

Core (mise à jour) :

```text
6 = mdi:package-up Core #green/green ; actif #amber/amber
```

Calendrier :

```text
1 = mdi:calendar #purple/purple ; actif #/red
```

Courrier :

```text
2 = mdi:mailbox Nons Lus #green/green ; actif #amber/amber
```

## Glance Minimal

Température :

```text
5 = Temperature ; >25 #rouge/rouge ; <19 #bleu/bleu
```

Humidité :

```text
4 = Humidité ; >60 #rouge/rouge
```

Luminosité :

```text
3 = mdi:sun-wireless Luminosité
```

Core (mise à jour) :

```text
6 = mdi:package-up Core ; actif #green/green
```

Calendrier :

```text
1 = mdi:calendar ; actif #/red
```

Courrier :

```text
2 = mdi:mailbox Inbox
```
