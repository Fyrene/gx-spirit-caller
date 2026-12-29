# Projection des bords du plateau sur la grille au seizième

Référence du port `dbbf0d9f9`. Oracle EUR local DeSmuME 2015 SoftRasterizer à taille native. Les repères EUR 7200 et 7201 sont comparés à PC 7196 et 7197 uniquement pour le diagnostic des deux poses identiques documentées dans solo-vertex-rgb6.md. Les scores du CSV gardent les compteurs d'origine. Les empreintes des écrans de l'oracle instrumenté concordent sur les témoins avec celles de référence.

## Opération isolée

Dans performViewportTransforms, l'oracle effectue la division homogène en simple précision avant la projection et la quantification au seizième. Le port utilisait le même inverse double que pour les attributs. Pour Y = 3673 et W = 4769, le bord supérieur projeté vaut 352,9997903 seizièmes avant troncature en double, contre 353 en simple. La ligne 22 était couverte à tort. Le test ajouté dans raster_grid.inc vérifie la première ligne couverte, la ligne exclue et la profondeur 4769. Le motif isolé donne les alphas 0, 31, 31 avant et 0, 0, 31 après aux lignes 21 à 23. La rampe de couleur et les neuf décalages existants restent conformes.

Le seul changement de production porte sur les coordonnées X et Y dans face. Les interpolations d'attributs, le test de profondeur et l'ordre des polygones restent intacts. Sur les deux poses, changer uniquement le calcul de l'intersection des arêtes à projection constante n'améliorait pas la couverture. La correction de projection fait passer les écarts RGB555 supérieurs de 1875 à 1870 et de 2027 à 1987. Les écarts inférieurs restent respectivement 0 et 188.

## Profondeur et ordre

Les listes EUR 7198 et 7199 alimentent les deux images de diagnostic. Les empreintes de couverture avant test de profondeur somment les contributions par coordonnée avec répétition. Une seconde empreinte dépend de l'ordre. Les compteurs distinguent fragments couverts, passant le test de profondeur et écrits après échantillonnage.

Sur la première pose, l'ID 60 couvre 23964 fragments dans les deux moteurs. Le tri d'essai par bornes verticales projetées rétablit les 16204 acceptations EUR au lieu de 23964. Les surfaces cachées étaient simplement traitées plus tôt. Pour l'ID 58, utiliser le W de la portée en simple précision rétablit la somme 911195763 au lieu de 911195785 et l'empreinte de profondeur par position. Cette variante change 7109 puis 7155 profondeurs finales. À projection initiale, ni le tri, ni ce changement de W, ni leur combinaison ne changent une couleur ou un alpha final sur les deux poses. Ces variantes restent hors production.

Pour l'ID 57, la projection seule rétablit les deux effectifs EUR (210186 → 210180 puis 210210 → 210212) et les deux empreintes de couverture indépendantes de l'ordre. La profondeur reste distincte. Même avec tri et W expérimental, à couverture et ordre concordants, on mesure 114847 passages contre 114872 et 69862 écritures contre 69844 sur la première pose. La seconde donne 115446 passages contre 115444 et 70473 écritures contre 70472. Une comparaison ciblée des valeurs 1/W après découpage, puis au départ et à chaque pas de la première portée divergente de l'ID 57, pourrait départager la précision du découpage et l'interpolation. Il faudrait établir un effet sur un fragment visible avant toute autre modification.

## Vérifications

Le jeu tourne avec les entrées et copies de sauvegardes des six préfixes du lot RGB6. Les témoins longs ont été traités en flux en mémoire, avec GX_LCD_HASH vérifié et sans fichier vidéo. Le code objet Linux de projection testé séparément et celui extrait de la bibliothèque recompilée ont des sections binaires identiques après objcopy -O binary. Les mesures de la boutique reprennent solo-shop-empty.md pour les compteurs inchangés. Seul l'écran supérieur à 6634 change sur 7078 compteurs, vérifié contre EUR en flux. La scène boutique passe de 816 à 817 paires exactes sur 833, avec 50164 → 50160 pixels divergents en haut et 12444 en bas. Les quatre pixels corrigés ne concernent pas les transitions déjà classées.

Sur les 50 témoins de duel précédemment dégradés, huit écarts supérieurs diminuent, deux augmentent et 40 gardent le même effectif. À 4200 il reste 3123 pixels différents. Sur les 1615 paires comparables du duel naturel, une seule reste exacte. La réduction des écarts est modeste.

Sur les 6100 paires du duel puzzle, 2173 s'améliorent, 729 se dégradent et une seule reste exacte. La réduction nette atteint 3943 pixels. Les 40 compteurs 7200 à 7239 ajoutent toutefois 34 écarts, dont un à 7201 et aucun à 7200. La différence de pose au même compteur reste déterminante. Aucune paire exacte perdue sur les parcours vérifiés. Les nombres du CSV par scène, duel, plateau et total se recouvrent.

Les tests visual-units passent sous Linux et Win64 sous Wine hors réseau. Les deux écrans concordent entre cibles aux 35456 compteurs. Les sauvegardes et journaux des six parcours sont identiques à la base sur chaque cible. Éditeur (1948), courrier (1580) et leçon (6750) gardent toutes leurs empreintes. Le lancement fenêtré gx-duel.exe --play sans audio se ferme au bout de 1692 images, quatre scènes et zéro désaccord signalé, sauvegarde inchangée. Aucun test sur Windows physique.

Empreintes SHA-256 des exécutables de contrôle

```
800bf4f91fbb41488f41602dd0edf8f2b9e596877dd576db136d031bd82a61c1  zedge/fstream
03c1086be65564b8389e2dc26ca499a8e67b8011cafca554dc68fd9c2a424d7f  zedge/newrun
cdd971d322fcf62556924edfce8a2db92ba9bff97a34d2f8eb69f96143679ebb  direct/win64/gx-duel.exe
d416d9a231f8cb7fd8e6216e49c473cbba4f06be0ce0b771536738d065b51277  direct/win64/title-run.exe
```
