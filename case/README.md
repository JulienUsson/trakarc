# Coque pour StickC Plus2

| Face | Dos | Intérieur |
|---|---|---|
| ![face](images/face.png) | ![dos](images/dos.png) | ![intérieur](images/coque.png) |

Coque de 31 × 51 × 17 mm, sans vis, sans fil et sans soudure : le StickC est enfermé entre la coque et un dos
coulissant, et trois touches appuient sur ses propres boutons.

## Impression

| Pièce | Fichier | Sens |
|---|---|---|
| Coque | `stl/coque.stl` | façade sur le plateau |
| Dos coulissant | `stl/dos.stl` | déjà orienté, languette vers le haut |
| Touche de façade | `stl/touche_facade.stl` | déjà orientée, appui vers le haut |
| Touche de l'index, en relief | `stl/touche_index_droitier.stl` ou `_gaucher` | déjà orientée, appuis vers le haut |
| Touche de la paume, en retrait | `stl/touche_paume_droitier.stl` ou `_gaucher` | déjà orientée, appuis vers le haut |

PETG conseillé. Couches de 0,2 mm, 3 périmètres, remplissage à 100 %, sans support. N'imprimer que les touches
de sa main : la coque et le dos sont les mêmes.

## Montage

1. Poser la coque façade vers le bas, l'ouverture USB vers soi.
2. Placer la touche de façade dans son logement, le petit appui vers le haut et du côté de l'écran.
3. Placer les deux touches latérales par l'intérieur. L'appui le plus étroit va contre le bouton du StickC.
   Vu de face, USB vers le bas, la touche de l'index est à gauche pour un droitier, à droite pour un gaucher.
4. Poser le StickC, écran vers le bas.
5. Glisser le dos depuis le côté USB jusqu'au clic.
6. Choisir la main dans les paramètres du firmware.

Pour ouvrir, soulever la languette du dos avec l'ongle, côté USB, et tirer.

## Réglages

| Problème | Cote dans `case.py` |
|---|---|
| Une touche latérale ne déclenche pas | baisser `NUB_GAP` par pas de 0,1 mm |
| Une touche latérale reste enfoncée | augmenter `NUB_GAP` par pas de 0,1 mm |
| Le dos coulisse trop dur ou flotte | augmenter ou baisser `LID_GAP` par pas de 0,05 mm |

## Modifier les cotes

    pip install cadquery
    python case.py

Le script régénère les fichiers et signale les collisions, touches relâchées et enfoncées. Les fichiers `step/`
s'ouvrent dans Fusion, FreeCAD ou Onshape pour une retouche ponctuelle.
