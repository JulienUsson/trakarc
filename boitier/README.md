# Boîtier de poche StickC Plus2 + 2 touches Gateron

![rendu](images/rendu_bas.png)

Boîtier de 39 × 73 × 18,5 mm. Il se tient dans la paume, écran visible, et les deux touches latérales se
pressent avec l'index et le majeur. Un trou de 4 mm reçoit une dragonne.

Avec les touches, la largeur est d'environ 51 mm avec les capuchons bas à imprimer, ou 54 mm avec des
capuchons de clavier standard.

Main droite : USB vers le haut, touches à gauche. Main gauche : retourner le boîtier, USB vers le bas, et
choisir « Main : gauche » dans les paramètres du firmware.

## Impression

| Pièce | Fichier | Sens |
|---|---|---|
| Coque | `stl/coque.stl` | face avant sur le plateau |
| Dos | `stl/dos.stl` | face extérieure sur le plateau |
| Poussoir d'alimentation | `stl/poussoir_power.stl` | debout, avec bordure |
| Capuchon bas, facultatif | `stl/capuchon_bas.stl` | dessus sur le plateau |
| Capuchon bas avec creux, pour repérer la touche principale | `stl/capuchon_bas_repere.stl` | dessus sur le plateau |

PLA ou PETG, couches de 0,2 mm (0,12 mm pour les capuchons), 3 périmètres. Les fichiers sont déjà orientés.
Imprimer d'abord un capuchon pour vérifier qu'il s'enfonce sur le Gateron.

## Matériel

- 2 interrupteurs Gateron (format MX) et 2 capuchons 1u
- 3 vis M3 × 10 à tête fraisée, vissées dans le plastique
- 3 fils Dupont mâles 2,54 mm, boîtier de 14 mm maximum

## Câblage

Sur le connecteur 8 broches du StickC (côté opposé à l'USB), suivre l'étiquette au dos :

| StickC | Touche |
|---|---|
| G26 | côté USB, une broche |
| G36/G25 | côté dragonne, une broche |
| GND | les deux touches, l'autre broche |

Les deux broches métalliques du Gateron n'ont pas de sens ; le plot central est en plastique.
Aucune résistance : le firmware active les pull-up internes. Ne jamais relier une touche au 5V.

## Montage

1. Flasher et tester avant de fermer.
2. Souder les fils sur les interrupteurs, couper les broches à ras des soudures et les isoler : elles
   arrivent à moins d'un millimètre du StickC.
3. Poser le poussoir dans son encoche, puis le StickC, écran contre la fenêtre et USB vers l'ouverture.
4. Glisser les interrupteurs dans les encoches de la paroi, collerette à l'extérieur, clips vers les
   extrémités du boîtier.
5. Brancher les fils.
6. Engager les ergots du dos dans les fentes côté poussoir, rabattre, visser.
7. Enfoncer les capuchons.

## Modifier les cotes

    pip install cadquery
    python boitier.py

Les fichiers `step/` s'ouvrent dans Fusion, FreeCAD ou Onshape pour une retouche ponctuelle.
