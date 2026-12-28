# Boîtier de poche StickC Plus2 + 2 touches Gateron

![rendu](images/rendu_bas.png)

Boîtier de 45 × 83 × 17,7 mm, à tenir et utiliser à une main, avec un trou de 4 mm pour une dragonne.
Les touches dépassent d'environ 13,5 mm avec un capuchon de clavier standard, ou de 10 mm avec le
capuchon bas à imprimer.

## Impression

| Pièce | Fichier | Sens |
|---|---|---|
| Coque | `stl/coque.stl` | face avant sur le plateau |
| Dos | `stl/dos.stl` | face extérieure sur le plateau |
| Support des touches | `stl/support_touches.stl` | face lisse sur le plateau |
| Poussoir d'alimentation | `stl/poussoir_power.stl` | debout, avec bordure |
| Capuchon bas, facultatif | `stl/capuchon_bas.stl` | dessus sur le plateau |
| Capuchon bas avec creux, pour repérer la touche principale au pouce | `stl/capuchon_bas_repere.stl` | dessus sur le plateau |

PLA ou PETG, couches de 0,2 mm (0,12 mm pour les capuchons), 3 périmètres. Les fichiers sont déjà orientés.
Imprimer d'abord le support pour vérifier que les Gateron s'y clipsent.

## Matériel

- 2 interrupteurs Gateron (format MX) et 2 capuchons 1u
- 4 vis M3 × 10 à tête fraisée, vissées dans le plastique
- 3 fils Dupont mâles 2,54 mm, boîtier de 14 mm maximum

## Câblage

Sur le connecteur 8 broches du StickC (côté opposé à l'USB), suivre l'étiquette au dos :

| StickC | Touche |
|---|---|
| G26 | gauche, une broche |
| G36/G25 | droite, une broche |
| GND | gauche et droite, l'autre broche |

Les deux broches métalliques du Gateron n'ont pas de sens ; le plot central est en plastique.
Aucune résistance : le firmware active les pull-up internes. Ne jamais relier une touche au 5V.

## Montage

1. Flasher et tester avant de fermer.
2. Clipser les interrupteurs dans le support, souder les fils, couper les broches à ras des soudures.
3. Poser le support contre l'ouverture de la coque.
4. Poser le poussoir dans son encoche, puis le StickC, écran contre la fenêtre et USB vers l'ouverture.
5. Brancher les fils, à plat sous les interrupteurs.
6. Engager l'ergot du dos dans la fente côté touches, rabattre, visser.
7. Enfoncer les capuchons.

## Modifier les cotes

    pip install cadquery
    python boitier.py stl

Les fichiers `step/` s'ouvrent dans Fusion, FreeCAD ou Onshape pour une retouche ponctuelle.
