# Éclairage du plateau et contributions RGB5

Base `823e81750`. Une seule règle de production change, dans shade de native/pc/raster.c. Pour chaque canal de chaque lumière, les contributions ambiante, diffuse et spéculaire sont ramenées séparément à un nombre entier de niveaux RGB5 avant addition. Dans gfx3d_glNormal, le cœur EUR DeSmuME 2015 af397ff3d1f208c27f3922cc8f2b8e08884ba893 décale séparément ces trois produits. Auparavant le port tronquait leur somme. Les fractions pouvaient donc ajouter un niveau, soit deux unités après expansion d'une composante positive en RGB6. Les normales, la table de brillance, le tri, la profondeur, les interpolateurs et la composition restent inchangés.

## Attribution par fragment

À la résolution native, une sonde en mémoire conserve pour chaque point observé l'identifiant, la profondeur, les coordonnées de texture entières, la couleur avant modulation, celle du fragment appliqué, le résultat et le fond précédent. Les empreintes des deux écrans EUR concordent avec les observations antérieures. Le port instrumenté reproduit les deux écrans de la base, puis ceux du port corrigé sur les préfixes de 7203 et 4204 compteurs. GX_LCD_HASH vérifié avant les rejeux, aucun fichier vidéo.

| Témoin EUR / PC à phase égale | Couleur source différente | Même fragment sur fond différent | Autres | Différences LCD haut avant → après | Différences RGB555 de la couche 3D avant → après |
|---|---:|---:|---:|---:|---:|
| Puzzle 7200 / 7196 | 100 | 110 | 0 | 210 → 0 | 264 → 0 |
| Puzzle 7201 / 7197 | 65 | 246 | 0 | 311 → 0 | 311 → 0 |
| Duel g085 4200 / 4195 | 6 | 3 | 112 | 121 → 121 | 195 → 195 |

À (117, 38) sur la première pose, l'ID 57 a la même profondeur 0x6583d et le même texel (266, 201). Les trois composantes avant modulation valent 49 dans l'oracle et 51 dans le port initial. Les pixels LCD valent respectivement 0x1706 et 0x1b26. À (67, 70), le fragment 58 a la même valeur modulée et le même alpha 15. Le fond 57 diffère avant la fusion. Sur les 110 fonds du premier témoin, 104 sont recouverts par l'ID 58, six par l'ID 57. Tous les écarts LCD du puzzle étudiés existent déjà en 3D.

Ces comparaisons de pose portent sur l'écran supérieur. Le bas conserve 0 puis 188 écarts aux deux poses du puzzle. Aucune image décalée ne compte comme nouvelle paire exacte. Une expérience isolée de précision des normales ne corrige aucun des 210 ou 311 écarts, elle reste hors production.

## Contrôle indépendant et suite

Le témoin synthétique check_light dans tests/visual_units.c utilise une direction transformée et une normale opposée. Les termes 31/32 et 31/64 donnent chacun zéro après troncature. Le port initial rend un niveau rouge et échoue au test. Les termes 62/32 et 93/64 donnent un niveau chacun. Les deux vérifications passent avec la correction.

Le témoin naturel indépendant g085 borne la portée de l'explication. Parmi les 112 autres écarts de l'écran haut, cinq ont des coordonnées de texture différentes et 107 ont le même RGB555 brut de la 3D. Par exemple, à (77, 16), la couche 3D est blanche et opaque des deux côtés mais l'écran affiche 0x79c4 côté EUR et 0 côté PC. L'étape suivante serait de comparer les priorités, les sprites et les plans 2D à cet endroit, en contrôlant leur état logique avant d'attribuer la différence à un calcul. Le rapprochement de la pose 3D n'implique pas que les plans 2D soient synchronisés.

## Rejeu réel sans décalage

Sur les 6100 paires comparables du duel puzzle, les écarts de l'écran haut passent de 144901988 à 130411671, soit une réduction de 14490317 (10,0 %). Le bas reste à 10746540. 4698 paires s'améliorent, 381 se dégradent, aucune exacte gagnée ou perdue. La seule paire exacte de cet extrait demeure exacte. Les 40 images de 7200 à 7239 gagnent toutes en fidélité, 6059 pixels au total. Il reste 15255 écarts en haut à 7200 et 15198 à 7201. Aux repères de victoire 12042 et 12043, les résultats ne changent pas. La cadence demeure une limite majeure.

Les lignes du CSV par scène, duel, plateau et total se recouvrent. Les 5050 compteurs g085, 7078 de la boutique, 1948 de l'éditeur, 1580 du courrier et 6750 de la leçon gardent toutes leurs empreintes. Sur les 13050 du puzzle, 5661 paires d'empreintes changent, dont des images non appariables. Au total les deux écrans concordent entre Linux et Win64 sous Wine hors réseau sur 35456 compteurs. Les journaux de jeu et les sauvegardes des six parcours sont identiques à la base sur les deux cibles. visual-units passe sur les deux cibles. Le lancement fenêtré gx-duel.exe --play sans audio se ferme au bout de 1692 images, quatre scènes et zéro désaccord signalé, sauvegarde inchangée. Aucun test sur Windows physique.

Empreintes SHA-256 des exécutables de contrôle

```
4358e7f6219a43aeeef38c07609a5eccb7091b4290557368f7b1eb3d560ffbaf  terms57/fstream
92ac4e721fd369c0de7b66ac0c03ce8dc49f8772ec11f9d184ac49b715a7d7d1  terms57/newrun
3929d6aefd959acb900d070255bb773c5a7fecdff789c426bbbb6bf4269224a1  direct/win64/gx-duel.exe
d24d3f1ae3dce24b0290708c8e63ecb7708643c8784a572f533c1e02c2d85d9c  direct/win64/title-run.exe
```
