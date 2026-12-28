# Boîtier de poche StickC Plus2 + 2 touches Gateron

| Droitier | Gaucher |
|---|---|
| ![droitier](images/rendu_droitier.png) | ![gaucher](images/rendu_gaucher.png) |

Boîtier de 39 × 73 × 16 mm, environ 54 mm de large avec des capuchons de clavier standard. Il se tient
dans la paume, écran visible, et les deux touches latérales se pressent avec l'index et le majeur.

- **Droitier** : tenu dans la main droite, touches à gauche, USB en haut.
- **Gaucher** : tenu dans la main gauche, touches à droite, USB en bas. Choisir « Main : gauche » dans les
  paramètres du firmware.

## Impression

| Pièce | Fichier | Sens |
|---|---|---|
| Coque | `stl/coque_droitier.stl` ou `stl/coque_gaucher.stl` | face avant sur le plateau |
| Dos | `stl/dos_droitier.stl` ou `stl/dos_gaucher.stl` | face extérieure sur le plateau |
| Poussoir d'alimentation | `stl/poussoir_power.stl` | debout, avec bordure |
| Capuchon bas, facultatif, dépasse de 3 mm de moins | `stl/capuchon_bas.stl` | dessus sur le plateau |
| Capuchon bas avec creux, pour repérer la touche principale | `stl/capuchon_bas_repere.stl` | dessus sur le plateau |

PETG conseillé, façade et dos ne font que 1,2 mm. Couches de 0,2 mm (0,12 mm pour les capuchons),
3 périmètres, remplissage à 100 %. Les fichiers sont déjà orientés.
Imprimer d'abord le dos, puis la coque, et vérifier que les Gateron se glissent dans ses encoches avant de souder.

## Matériel

- 2 interrupteurs Gateron (format MX) et 2 capuchons 1u compatibles MX
- 3 vis M3 × 10 à tête fraisée, vissées dans le plastique
- 3 fils Dupont mâles 2,54 mm, boîtier de 14 mm maximum

## Câblage

Sur le connecteur 8 broches du StickC (côté opposé à l'USB), suivre l'étiquette au dos :

| StickC | Touche |
|---|---|
| G26 | côté USB, une broche |
| G36/G25 | côté opposé à l'USB, une broche |
| GND | les deux touches, l'autre broche |

Les deux broches métalliques du Gateron n'ont pas de sens ; le plot central est en plastique.
Aucune résistance : le firmware active les pull-up internes. Ne jamais relier une touche au 5V.

## Montage

| Droitier | Gaucher |
|---|---|
| ![droitier](images/interieur_droitier.png) | ![gaucher](images/interieur_gaucher.png) |

Jaune : StickC. Noir : Gateron. Violet : place des connecteurs Dupont. Rose : poussoir d'alimentation.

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
