# Trakarc

Compteur de flèches et de points pour le tir à l'arc, sur M5StickC Plus2, utilisable d'une seule main.

## Modes

- **Compteur** : compte les flèches, une par une ou par volée.
- **Score** : saisit la valeur de chaque flèche et affiche le total. Blasons classique (10 à 1), trispot
  (10 à 6) et campagne (6 à 1). `X` compte pour 0.
- **Paramètres** : remise à zéro, blason, taille de volée (2 à 12), luminosité, main.

Changer de blason remet le score à zéro. Les valeurs sont conservées à l'extinction.

## Commandes

L'écran est en portrait. La touche principale est celle du haut (index), la secondaire celle du bas
(majeur). Les boutons A et B du StickC restent actifs et doublent
les deux touches externes.

| | Touche principale (A) | Touche secondaire (B) |
|---|---|---|
| Compteur | +1, appui long : + une volée | -1, appui long (1,5 s) : remise à zéro |
| Score | choisir la valeur de la flèche, maintenir pour défiler | valider, appui long (1,5 s) : remise à zéro |
| Paramètres | changer la valeur | réglage suivant |

Bouton d'alimentation :

- appareil éteint : maintenir 2 s pour allumer ; continuer à maintenir 1 s de plus remet tout à zéro ;
- appareil allumé : appui court pour changer de mode, maintenir 2 s pour éteindre.

Le réglage « Main » adapte l'appareil : USB vers le haut pour la main droite, vers le bas pour la main
gauche. Il retourne l'écran et inverse les deux touches.

L'écran baisse après 3 s sans appui et s'éteint après 5 s. Le premier appui le rallume sans rien compter.
Après 30 min de veille, l'appareil s'éteint.

## Câblage des touches externes

Contacts normalement ouverts, sur le connecteur 8 broches, sans résistance :

| StickC | Touche |
|---|---|
| G26 | côté USB |
| G36/G25 | côté opposé |
| GND | commun |

Ne jamais relier une touche au 5V.

## Boîtier

Le dossier [`boitier/`](boitier/) contient un boîtier de poche à imprimer en 3D pour le StickC et deux
interrupteurs Gateron, avec sa notice de montage.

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
