# Trakarc

Compteur de flèches et de points pour le tir à l'arc, sur M5StickC Plus2, utilisable d'une seule main.

![Écrans](images/interface.png)

## Modes

- **Compteur** : compte les flèches, une par une ou par volée.
- **Score** : saisit la valeur de chaque flèche et affiche le total et la volée en cours. Blasons classique (10 à 1), trispot
  (10 à 6), campagne (6 à 1) et tout ou rien (1 si touché, 0 sinon). `X` compte pour 0.
- **Historique** : comptages et séances de score passés.
- **Profil** : profil (1 à 3), taille de volée (2 à 12), séance (libre ou 6, 10, 12, 20 ou 24 volées), blason, distance (aucune, 18 m, ou de 10 à 70 m de 5 en 5), remise à zéro.
- **Paramètres**, deuxième page du même onglet : luminosité, extinction de l'écran (5, 15, 30 ou 60 s), main, mise à jour.

Sur l'écran de score, hors saisie d'une flèche, un appui court sur le côté fait défiler trois pages, puis
revient au score :

- **Résumé** : moyennes par flèche et par volée, meilleure et dernière volée, flèches manquées.
- **Répartition** : nombre de flèches par valeur.
- **Volées** : total des 7 dernières volées, la meilleure en vert, celle en cours en gris.

Les volées sont découpées selon la taille réglée, jusqu'à 720 flèches par séance.

![Statistiques](images/stats.png)

### Séances

Avec un nombre de volées choisi dans « Séance », l'écran affiche la volée en cours sur le total, puis « Séance finie ».
Un appui court sur le côté affiche alors le résumé.

![Séance](images/seance.png)

### Historique

Remettre à zéro le compteur ou le score range sa valeur dans l'historique, si elle compte au moins une volée. Le bouton
de façade passe des comptages aux séances de chaque blason et distance déjà utilisés :

- **Comptages** : nombre de flèches de chacun, et total cumulé.
- **Blasons** : points et moyenne de chaque séance, et meilleure moyenne, comptée à partir de 30 flèches. Chaque distance a son
  record.

Chaque ligne porte la date de sa dernière flèche, ou un numéro si l'appareil n'était pas à l'heure. Il se met à l'heure
par Wi-Fi à chaque « MàJ », même sans nouvelle version, et la garde éteint tant que la batterie n'est pas vide.

Les 30 derniers comptages et les 30 dernières séances sont gardés. Un appui long sur le côté propose d'effacer la liste
affichée.

![Historique](images/historique.png)

### Profils

Trois profils séparent par exemple plusieurs arcs. Chacun a son compteur, son score en cours, son historique, ses records
et ses réglages de volée, de séance, de blason et de distance. Luminosité, écran, main et Wi-Fi sont communs. Changer de
profil n'interrompt pas la séance en cours : elle attend le retour sur ce profil. `P2` ou `P3` s'affiche en bas à gauche
quand un de ces profils est actif. Les remises à zéro ne touchent que le profil actif.

![Profils](images/profils.png)

### Corriger une flèche

Pendant la saisie d'une flèche, un appui long sur le côté reprend la flèche précédente pour la corriger. Pour la
supprimer, changer de mode sans la valider. Une fois la séance finie, le bouton de façade reprend la dernière flèche.

Changer de blason ou de distance range la séance et remet le score à zéro. Les valeurs sont conservées à l'extinction.

## Commandes

L'appareil se tient USB vers le bas, le pouce sur le bouton de façade, qui est le principal, et l'index sur le côté.

| | Pouce (façade) | Index (côté) |
|---|---|---|
| Compteur | +1, appui long : + une volée | -1, appui long (1,5 s) : remise à zéro |
| Score | choisir la valeur de la flèche, maintenir pour défiler | en saisie : valider, appui long (1,5 s) : flèche précédente ; sinon : statistiques, appui long : remise à zéro |
| Historique | liste suivante | entrées plus anciennes, appui long : effacer la liste |
| Profil et paramètres | changer la valeur, maintenir pour faire défiler la volée ou la distance | réglage suivant, appui long : autre page |

Le bouton du côté paume change de mode ; le maintenir 2 s éteint l'appareil.

Le réglage « Main » échange les deux côtés :

| | Main droite | Main gauche |
|---|---|---|
| Index | bouton gauche (C) | bouton droit (B) |
| Paume | bouton droit (B) | bouton gauche (C) |

Pour allumer, maintenir 2 s le bouton gauche (C), quelle que soit la main ; continuer à maintenir 1 s de
plus remet tout à zéro. Maintenir ce même bouton 6 s coupe toujours l'alimentation.

Sans appui, l'écran s'éteint après 5 s, ou selon le réglage « Écran » ; il baisse 2 s avant. Le premier appui le rallume sans rien compter.
Après 30 min de veille, l'appareil s'éteint.

## Boîtier

Le dossier [`case/`](case/) contient une coque à imprimer en 3D, sans vis ni câblage.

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

## Mise à jour par Wi-Fi

La première installation se fait par USB. Un appareil déjà équipé d'une version sans mise à jour Wi-Fi doit
aussi passer une fois par l'USB, car le découpage de la mémoire change ; scores et réglages sont conservés.

Ensuite, à la page Paramètres, choisir « MàJ » et appuyer sur le bouton de façade :

1. La première fois, scanner le QR code avec un téléphone. Il rejoint le réseau `Trakarc`, où une page permet
   de choisir le Wi-Fi et de saisir son mot de passe. L'appareil le retient.
2. L'appareil compare sa version à la dernière publiée sur GitHub, l'installe si elle diffère et redémarre.

Le bouton de façade annule la connexion. Si le téléchargement échoue, l'ancienne version reste en place. Sans
USB, il faut au moins 20 % de batterie.

### Publier une version

Changer le numéro dans le fichier [`VERSION`](VERSION), par exemple `v1.0.2`, et fusionner sur `master`. GitHub
Actions compile alors le firmware, puis crée le tag et la release, que les appareils trouvent aussitôt. C'est
faisable depuis un téléphone, avec l'éditeur de GitHub.

## Police

L'interface utilise [Barlow Semi Condensed](https://github.com/jpt/barlow), sous licence
[OFL](fonts/OFL.txt). `src/font_data.*` est généré à partir des fichiers TTF par
`python fonts/make_fonts.py <dossier>` (Pillow requis).
