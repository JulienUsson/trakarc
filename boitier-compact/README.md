# Coque compacte StickC Plus2

| Face | Dos |
|---|---|
| ![face](images/face.png) | ![dos](images/dos.png) |

Coque de 30 × 51 × 16 mm, sans vis, sans fil et sans soudure : le StickC se clipse dedans et ses propres
boutons servent de touches. La même coque convient aux deux mains, seule la position des touches change.

## Impression

| Pièce | Fichier | Sens |
|---|---|---|
| Coque | `stl/coque.stl` | façade sur le plateau |
| Touche de l'index, en relief | `stl/touche_index.stl` | déjà orientée, appuis vers le haut |
| Touche de la paume, en retrait | `stl/touche_paume.stl` | déjà orientée, appuis vers le haut |

PETG conseillé pour la souplesse des clips. Couches de 0,2 mm, 3 périmètres, remplissage à 100 %.

## Montage

Vu de face, USB vers le bas :

| | Main droite | Main gauche |
|---|---|---|
| Touche de l'index | fenêtre de gauche | fenêtre de droite |
| Touche de la paume | fenêtre de droite | fenêtre de gauche |

1. Placer les deux touches par l'intérieur. Le petit appui central va contre le bouton du StickC : en bas à
   gauche, en haut à droite.
2. Glisser le haut du StickC sous le rebord de la coque, écran contre la fenêtre.
3. Appuyer sur le bas jusqu'au clic des deux ergots.
4. Choisir la main dans les paramètres du firmware.

Si une touche reste enfoncée ou ne déclenche pas, ajuster `FLANGE` dans `boitier.py` par pas de 0,1 mm
(moins : plus de jeu, plus : contact plus tôt).

## Modifier les cotes

    pip install cadquery
    python boitier.py

Les fichiers `step/` s'ouvrent dans Fusion, FreeCAD ou Onshape pour une retouche ponctuelle.
