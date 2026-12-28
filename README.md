# Trakarc

Compteur de flèches et de points pour le tir à l'arc, sur M5StickC Plus2, utilisable d'une seule main.

## Modes

- **Compteur** : compte les flèches, une par une ou par volée.
- **Score** : saisit la valeur de chaque flèche et affiche le total. Blasons classique (10 à 1), trispot
  (10 à 6) et campagne (6 à 1). `X` compte pour 0.
- **Paramètres** : remise à zéro, blason, taille de volée (2 à 12), luminosité, main.

Changer de blason remet le score à zéro. Les valeurs sont conservées à l'extinction.

## Commandes

L'appareil se tient USB vers le bas, le pouce sur le bouton de façade et l'index sur le côté.

| | Index (côté) | Pouce (façade) |
|---|---|---|
| Compteur | +1, appui long : + une volée | -1, appui long (1,5 s) : remise à zéro |
| Score | choisir la valeur de la flèche, maintenir pour défiler | valider, appui long (1,5 s) : remise à zéro |
| Paramètres | changer la valeur | réglage suivant |

Le bouton du côté paume change de mode ; le maintenir 2 s éteint l'appareil.

Le réglage « Main » échange les deux côtés :

| | Main droite | Main gauche |
|---|---|---|
| Index | bouton gauche (C) | bouton droit (B) |
| Paume | bouton droit (B) | bouton gauche (C) |

Pour allumer, maintenir 2 s le bouton gauche (C), quelle que soit la main ; continuer à maintenir 1 s de
plus remet tout à zéro. Maintenir ce même bouton 6 s coupe toujours l'alimentation.

L'écran baisse après 3 s sans appui et s'éteint après 5 s. Le premier appui le rallume sans rien compter.
Après 30 min de veille, l'appareil s'éteint.

## Boîtier

Le dossier [`boitier-compact/`](boitier-compact/) contient une coque à imprimer en 3D, sans vis ni câblage.

## Installation

Avec [devenv](https://devenv.sh) :

```bash
devenv shell
flash
```

Ou avec PlatformIO seul :

```bash
pio run --target upload
```
