# Interpolation verticale des textures du solo EUR

Base df18689c6, sauvegarde g085, parcours disk au compteur logique 4 200. Le code de production modifié est limité à face dans native/pc/raster.c. Aucune correction de phase, de pose, de file de transferts ou de cadence. Le test check_span de native/tests/visual_units.c ajoute une rampe sans ressources du jeu.

## Témoin à pose concordante

Le module local DeSmuME 2015 SoftRasterizer provient du paquet source Fedora de révision af397ff3d1f208c27f3922cc8f2b8e08884ba893. La sonde relève trois nouvelles coordonnées à résolution native. Les blocs 90 et 91 et les empreintes des deux écrans correspondent à la référence installée. Les comparaisons portent sur la même soumission et le même compteur. Aucun décalage temporel ni substitution de matrice.

Sur le quadrilatère translucide 58, alpha 9, les deux moteurs donnent les quatre mêmes sommets après projection. Le haut va de (32,1875 / 63,625) à (63,625 / 63,625), W égal à 91 304. Le bas va de (12,375 / 73,25) à (50,375 / 73,25), W égal à 75 689. La plage UV va de 64 à 96 en U et de 0 à 32 en V. Les intervalles horizontaux vont de 28 à 61 exclu et de 24 à 58 exclu. Aux deux premiers points, l'opaque 57 fournit le même fond en RGB6 et le fragment 58 passe le même test de profondeur. Le troisième point contrôle une surface opaque distincte.

| Point | ID, alpha | Profondeurs fond / source | Fond RGB6 | U entier avant | U entier EUR et après | RGB555 avant | RGB555 EUR et après |
|---|---|---|---|---:|---:|---|---|
| (28,66) | 58, 9 | 115736 / 86881 | 30 41 2 | 64 | 63 | 2aea | 05eb |
| (24,68) | 58, 9 | 111298 / 83476 | 33 37 2 | 63 | 64 | 05ac | 2acb |
| (87,57) | 60, 31 | 16777215 / 104234 | 33 47 59 | 8 | 7 | 08ad | 08a8 |

Le premier écart de calcul isolé est la progression verticale des attributs de texture. Le PC calculait chaque intersection indépendamment en double précision avant de convertir en float. Sur l'arête gauche à la ligne 66, le réciproque W normalisé de référence vaut 0,0471448377 contre 0,0471448400 avant conversion dans le port. Le décalage de 0,375 ligne au premier échantillon puis les additions successives en simple précision donnent U égal à 63,9999962 à la ligne 66 et 64 à la ligne 68. Le choix du texel s'inverse entre ces deux lignes. Un biais fixe ne reproduirait pas les deux résultats.

Le port initialise 1/W, U/W et V/W sur la première ligne couverte de chaque arête, puis conserve leur pas vertical en simple précision. Les intersections géométriques, l'éclairage, la profondeur et le mélange gardent leurs calculs. Le test synthétique place les extrémités verticales à 91,6875 et 101,1875. Il exige les texels 64 et 63 aux lignes 93 et 95. L'ancien binaire de bibliothèque échoue avec cette rampe.

## Mesure de sortie

Le rejeu réel au compteur 4 200 passe de 3 164 à 3 144 pixels différents sur 49 152 en haut. Vingt pixels corrigés et aucune perte à ce compteur. Le bas reste exact. Les autres repères du duel passent de 3 244 à 3 225 en haut à 4 199 et de 2 258 à 2 215 à 4 448. Le plateau jouable reste imparfait. La différence de phase des autres objets animés demeure hors de ce correctif.

Empreintes SHA-256

- Sonde locale EUR `07847b9851555d945e570e2e29309094f6817ddb351521870346faf1265bd49b`
- Haut EUR `437782ac10ed94e5e8181f32c1910cdbb6ec46f0b60bc7fba1e65a2037994a38`
- Haut PC après correction `f5d5ebc7b0e8cc6b4094c4f7ea7fa2f3cfa5f5c2ff0593d2c75a75bc96a56633`
- Bas EUR et PC `8c599a7bc11485f2a3cd46933be070fd2eecdbc5567ad9e3af543ee1a415c2e4`
- Linux title-run `33436d34ee85e5f6cecfc94a42702b50ec7c1b82d0078139f086df975bd4e420`
- Win64 title-run `a22655221f19fbaeb2b821023767f1a08c5b3392f6e53b1bf099c1923c8124c1`
- Win64 gx-duel `3919b33ae0b4d6a760ce9ea94d07af7e18181a3c06d80e63b92457901c01c7cc`

## Non-régression

Préfixes solo_visual identiques au lot précédent, disk 5 050, shop 7 078, deck 1 948 et mail 1 580. Seules les empreintes et les mesures numériques sont conservées. Les 15 656 paires d'empreintes LCD coïncident entre Linux et Win64 sous Wine hors réseau. Les journaux et sauvegardes des deux cibles restent identiques à leur base. Les unités visuelles passent sur les deux cibles. Le lancement fenêtré gx-duel --play sous Wine, audio désactivé, se ferme normalement après 1 692 images et quatre scènes, sans divergence signalée, sauvegarde inchangée.

Les intervalles SCENES du CSV couvrent 6 291 compteurs. Après retrait de 92 absents, 114 répétés et deux exclus, 6 083 paires sont comparables. Le total des pixels divergents en haut passe de 19 577 717 à 19 516 268. Le bas reste à 2 252 828. Les colonnes better et worse comptent 1 565 paires améliorées et 122 détériorées (70 dans le parcours du duel, 52 en boutique). Les paires exactes passent de 4 088 à 4 144. Les 56 gains proviennent de la boutique, sans perte de paire exacte. L'éditeur et le courrier gardent les mêmes empreintes sur leurs préfixes complets. Le test ne couvre ni Windows physique ni l'ensemble des scènes.
