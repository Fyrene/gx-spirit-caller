# Découpage des faces et pas d'interpolation sur le plateau EUR

Base du port `18e114d8e`. Oracle local DeSmuME 2015 SoftRasterizer af397ff3d1f208c27f3922cc8f2b8e08884ba893 à taille native. Les empreintes SHA-256 des deux écrans instrumentés sont celles des références existantes aux trois témoins retenus. Les comparaisons de phase servent uniquement au diagnostic. Les scores du parcours restent aux compteurs d'origine.

## Ce que mesure la sonde

Pour le groupe 57, chaque segment horizontal est identifié par la ligne, la première colonne, la largeur, les deux valeurs de 1/W aux extrémités et le pas horizontal. Les trois flottants sont comparés sur leurs bits en unités PC. La comparaison par empreintes tient compte des doublons et ignore l'ordre des faces. Le fichier solo-clip-spans.csv donne le nombre de correspondances pour chaque étape cumulative. La sonde n'entre pas dans le port.

| EUR / PC à phase égale | Segments EUR | Base | Intersection en float | Puis ordre XYZ | Puis pas par multiplication |
|---|---:|---:|---:|---:|---:|
| Puzzle 7200 / 7196 | 4833 | 3508 | 3692 | 3843 | 4833 |
| Puzzle 7201 / 7197 | 4826 | 3442 | 3647 | 3876 | 4826 |
| Duel g085 4200 / 4195 | 3471 | 2661 | 2956 | 3033 | 3471 |

Les deux poses du puzzle ont les mêmes effectifs des deux côtés. Le duel indépendant retrouve les 3471 segments EUR de la liste 4198 mais conserve 15 segments supplémentaires côté PC. La présence de tous les segments attendus ne démontre donc pas une couverture intégralement identique sur ce duel.

## Mécanisme

Le port coupait les faces dans l'ordre Z, Y, X avec une interpolation double depuis le premier sommet rencontré. L'oracle part du sommet intérieur, calcule l'intersection en simple précision et traite X, Y, Z. À un coin coupé sur deux axes, les attributs des nouveaux sommets dépendent des arêtes déjà créées. Le port fixe la coordonnée du plan à ±W et garde une interpolation double de secours si le dénominateur devient nul en simple précision. Sur chaque ligne, le pas des trois attributs de texture utilise un même inverse de largeur arrondi en float.

Le trapèze sans texture ajouté dans raster_grid.inc traverse les plans gauche et supérieur. La composante rouge du coin vaut 21 sur 63 dans l'ordre XYZ contre 22 en commençant par Y. Le test échoue sur la base et passe avec la correction. Les contrôles existants de grille et de profondeur sont maintenus.

Le changement visible dominant vient de l'ordre des plans. À 7196 et 7197, changer seulement la précision des intersections modifie 10 et 2 pixels RGB555 de la couche 3D. Avec l'ordre XYZ, 5646 et 5649 pixels changent avant composition. La multiplication par l'inverse de largeur rétablit les derniers pas de 1/W, sans changement du nombre de pixels RGB555 modifiés sur ces deux poses. Ni le tri ni le test de profondeur n'ont changé.

Après composition à phase égale, le puzzle passe de 1870 à 210 puis de 1987 à 311 écarts en haut, avec 0 puis 188 en bas avant et après. Le duel à phase égale reste à 121 écarts en haut. Au compteur réel 4200 il en reste 3123. La correction réduit en revanche les écarts de 6452 à 3177 à 3600. Les gains à phase égale ne sont jamais ajoutés au bilan réel.

## Profondeur et limites

L'empreinte de couverture indépendante de l'ordre reste celle de l'oracle sur les deux témoins du puzzle (210180 et 210212 fragments). Les sommes des profondeurs candidates avant test se rapprochent. Ce sont des sommes signées par différence, des écarts individuels peuvent se compenser.

| Liste | Somme EUR | Somme de départ | Somme après | Tests passés EUR / PC après | Écritures EUR / PC après |
|---|---:|---:|---:|---:|---:|
| 7198 | 55891400835 | 55891758802 | 55891406574 | 114872 / 80714 | 69844 / 56979 |
| 7199 | 55915534549 | 55915893117 | 55915529021 | 115444 / 80763 | 70472 / 56986 |

Les empreintes de profondeur par position restent différentes. Le calcul du W de profondeur utilise toujours un échantillon indépendant des coordonnées de texture et l'ordre des faces diffère. L'égalité des pas de texture ne permet pas de déclarer ces deux états équivalents. Le prochain diagnostic utile serait d'identifier les fragments visibles qui expliquent les 210 pixels du premier témoin à pose égale, en distinguant couleurs interpolées et composition. La cadence reste la limite principale sur le plateau à compteur identique.

## Contrôles au même compteur

Les mesures du duel et du puzzle sont reprises en flux contre EUR. En boutique, le calcul réutilise la base solo-viewport.md pour les empreintes inchangées. Les six paires modifiées (6526, 6529, 6576, 6629, 6675, 6676) ont été revérifiées contre EUR en flux. Elles deviennent exactes, soit 823 sur 833 au lieu de 817, sept pixels corrigés en haut. Aucun changement dans les empreintes de l'éditeur (1948 compteurs), du courrier (1580) ou de la leçon (6750). Parmi les 50 témoins du duel précédemment dégradés, dix s'améliorent, trois se dégradent et 37 gardent leur nombre de pixels divergents en haut.

Le duel naturel gagne 57481 pixels sur 1615 paires comparables, avec 305 améliorations et 35 dégradations. Le duel puzzle gagne 17379 pixels sur 6100 paires, avec 2965 améliorations et 2178 dégradations. Chacun de ces deux extraits garde une seule paire exacte. À 7200, le rejeu réel conserve 15403 pixels différents en haut. À 7201, il passe de 15359 à 15352. Les lignes de total, de duel et de plateau du CSV se recouvrent. Bilan avec la boutique, 74867 pixels divergents en moins, six paires exactes gagnées et aucune perdue.

Les deux écrans concordent entre Linux et Win64 sous Wine hors réseau sur les 35456 compteurs des six préfixes. Journaux et sauvegardes identiques à la base pour chaque cible. Vérification de GX_LCD_HASH avant rejeu, empreintes et flux en mémoire, aucun fichier vidéo. visual-units passe sur les deux cibles. Le lancement fenêtré gx-duel.exe --play sans audio se ferme normalement après 1692 images, quatre scènes et zéro désaccord signalé. Sauvegarde inchangée. Aucun test sur Windows physique.

Empreintes SHA-256 des exécutables de contrôle

```
947a29272c2e3141499f75d3078e43afebd0757d55c4cce4b687fb0a2da8db0e  inv57/fstream
fa3a37017eb8226d5b8a100b340959fc04d0792ed887e46c1e81fe4ed1be1d4c  inv57/newrun
db7f56bee01cf59aa54d5b45e8a09178280242babc04743cde5a00b6c9359aa7  direct/win64/gx-duel.exe
4b9a1e8b3bed3f54236667d2654a4c0d2525af93c9fa8a20d89e57c07586c8d8  direct/win64/title-run.exe
```
