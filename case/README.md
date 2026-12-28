# Coque pour StickC Plus2

| Face | Dos | Intérieur |
|---|---|---|
| ![face](images/face.png) | ![dos](images/dos.png) | ![intérieur](images/coque.png) |

Coque de 31 × 51 × 18 mm (35 × 51 × 20 mm avec les touches), sans vis, sans fil et sans soudure : le StickC est enfermé entre la coque et un dos
coulissant, et trois touches appuient sur ses propres boutons.

## Impression

| Pièce | Fichier | Sens |
|---|---|---|
| Coque | `stl/coque.stl` | façade sur le plateau |
| Dos coulissant | `stl/dos.stl` | déjà orienté, languette vers le haut |
| Touche de façade | `stl/touche_facade.stl` | déjà orientée, relief vers le haut |
| Touche de l'index | `stl/touche_index_droitier.stl` ou `_gaucher` | déjà orientée, sur la tranche |
| Touche de la paume, moins en relief | `stl/touche_paume_droitier.stl` ou `_gaucher` | déjà orientée, sur la tranche |
| Dos à clip, au choix à la place du dos | `stl/dos_clip.stl` | déjà orienté, languette vers le haut |
| Clip | `stl/clip.stl` | déjà orienté, sur la tranche |

PETG conseillé. Couches de 0,2 mm, 3 périmètres, remplissage à 100 %, sans support, avec
une bordure pour les touches latérales. N'imprimer que les touches
de sa main : la coque et le dos sont les mêmes.

## Montage

1. Poser la coque façade vers le bas, l'ouverture USB vers soi.
2. Placer la touche de façade dans son logement, la partie haute du côté de l'écran.
3. Placer les deux touches latérales par l'intérieur. L'appui le plus étroit va contre le bouton du StickC.
   Vu de face, USB vers le bas, la touche de l'index est à gauche pour un droitier, à droite pour un gaucher.
4. Poser le StickC, écran vers le bas.
5. Glisser le dos depuis le côté USB jusqu'au clic.
6. Vérifier que la partie en relief des touches latérales est devant le bouton : c'est là qu'on appuie.
7. Choisir la main dans les paramètres du firmware.

### Avec le clip

![clip](images/clip.png)

Avant l'étape 5, passer le bras du clip dans la fente du dos, depuis l'intérieur, puis le basculer jusqu'à ce que son
pied soit à plat dans le creux. Le StickC le bloque ensuite en place. Le clip se porte USB vers le bas, sur une ceinture
ou un bord de carquois de 2 à 4 mm d'épaisseur, et ajoute 8 mm à l'arrière.

Pour ouvrir, soulever la languette du dos avec l'ongle, côté USB, et tirer.

## Réglages

| Problème | Cote dans `case.py` |
|---|---|
| Une touche latérale ne déclenche pas | baisser `NUB_GAP` par pas de 0,1 mm |
| Une touche latérale reste enfoncée | augmenter `NUB_GAP` par pas de 0,1 mm |
| La touche de façade ne déclenche pas toujours | augmenter `FRONT_PAD` par pas de 0,1 mm |
| La touche de façade reste enfoncée | baisser `FRONT_PAD` par pas de 0,1 mm |
| La touche de façade frotte ou bouge dans son logement | augmenter ou baisser `FRONT_GAP` par pas de 0,05 mm |
| Le clip serre trop ou pas assez | baisser ou augmenter `CLIP_T` par pas de 0,2 mm |
| Le dos coulisse trop dur ou flotte | augmenter ou baisser `LID_GAP` par pas de 0,05 mm |

Le relief des touches se règle avec `INDEX`, `PALM` et `FRONT_OUT`, sans réimprimer la coque.

## Modifier les cotes

    pip install cadquery
    python case.py

Le script régénère les fichiers et signale les collisions, touches relâchées et enfoncées. Les fichiers `step/`
s'ouvrent dans Fusion, FreeCAD ou Onshape pour une retouche ponctuelle.
