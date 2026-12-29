# Interpolation des couleurs de sommets du solo EUR

Base ad11b1a08. Deux fonctions de production modifiées dans native/pc/raster.c, face et fragment. La scène, le calcul de lumière, l'horloge, les commandes, les textures et les sauvegardes restent inchangés.

## Où les rendus divergent

Mesure diagnostique limitée aux deux repères du plateau du puzzle, avec la révision Fedora af397ff3d1f208c27f3922cc8f2b8e08884ba893 de DeSmuME 2015 SoftRasterizer à résolution native. Les empreintes SHA-256 des écrans après instrumentation concordent avec les observations antérieures aux deux repères EUR. Linux reproduit les 7 212 paires de sa référence avec la sonde de matrices. Les comparaisons de phase ne modifient jamais les scores au même compteur.

À 7 200 EUR et 7 196 PC, même phase 165 de l'objet 1, mêmes commandes et transformations. La liste EUR 7 198 est rendue à la ligne 262 du compteur 7 199. Pour les 2 480 sommets, les empreintes des séries de matrices de projection et de vue utilisées par SetVertex et emit, coordonnées locales, positions après projection, références de texture, palette et attributs de polygones concordent. La sonde native compte une seule des deux traversées opaque et translucide du même maillage. Les deux banques de textures et les quatre blocs de palette suivis ont les mêmes empreintes au rendu. Le contrôle voisin à 7 201 / 7 197 donne les mêmes concordances.

Avant composition 2D, les 49 152 pixels sont opaques sur les deux moteurs. Les empreintes des couleurs RGB6, RGB5 et des profondeurs divergent dans les douze bandes de seize lignes. Le CSV des témoins décrit ces empreintes de diagnostic avant correction. Chaque série utilise un accumulateur 64 bits initialisé à zéro, un XOR par valeur entière puis une multiplication par 1 099 511 628 211 modulo 2⁶⁴. Les empreintes des banques sont calculées séparément en FNV-1a 32 bits.

À 7 210 EUR et 7 206 PC, même phase 175 mais 2 484 sommets contre 2 480. Quatre sommets supplémentaires apparaissent aussi côté PC à 7 207. Ce deuxième témoin est mixte et ne suffit pas à lui seul pour isoler une opération graphique.

## Mécanisme vérifié

Dans le module de référence, SetVertex étend chaque canal des sommets de cinq à six bits avant le découpage des polygones. Le rasteriseur interpole ces valeurs et arrondit le résultat avant la modulation. Un canal initial nul reste nul. Sinon, sa valeur devient deux fois le canal plus un. Le port étendait après avoir arrondi à cinq bits, rendant impossible un canal pair non nul avant modulation. Sur les fragments acceptés du groupe 57 de la soumission 7 198, la référence en produit 11 196, contre zéro sur la base native. La version corrigée en produit 12 447. Les nombres de fragments acceptés diffèrent encore, 69 844 contre 56 979. Il reste donc d'autres écarts de couverture, d'ordre ou de profondeur à isoler. L'égalité de l'alpha final ne démontre pas l'égalité des fragments intermédiaires.

Le test de rampe synthétique représentait l'ancien arrondi. Pour une largeur de 128 et des sommets rouge 0 et 63, la troisième colonne après le début vaut 189/128, soit 1 après arrondi, puis 0 en RGB555. Le premier rouge 1 en RGB555 passe à la quatrième colonne après le début. Le test vérifie ce seuil et désormais les 128 niveaux RGB6 pour chacune des neuf positions sous-pixel. Il échoue contre la bibliothèque précédente et passe sur les deux cibles corrigées.

## Témoins à phase égale, hors score

| LCD EUR / PC | Écarts haut avant | Après | Bas avant et après |
|---|---:|---:|---:|
| 7200 / 7196 | 2 369 | 1 875 | 0 |
| 7201 / 7197 | 2 381 | 2 027 | 188 |
| 7210 / 7206 | 6 119 | 5 483 | 0 |

## Mesures au même compteur

Les relevés du CSV mesures proviennent du comparateur RGB555 en flux. Les entrées, la scène et l'état logique du duel sont vérifiés avant le comptage. Absents, répétitions et désaccords logiques sont exclus. Les lignes total, duel et plateau recouvrent des segments du même parcours.

Sur le duel naturel, 1 460 paires s'améliorent et 28 se détériorent. Le compteur 4 200 passe de 3 130 à 3 123 pixels différents en haut. L'invocation passe de 2 551 353 à 2 246 893 écarts cumulés. Parmi les 48 puis 2 détériorations déjà suivies, 43 s'améliorent, 5 sont inchangées et 2 reculent, à 4 442 de 2 301 à 2 339, et à 4 976 de 3 199 à 3 201. Ces compteurs ne sont pas déclarés exacts.

Sur les 6 100 paires du duel puzzle, le nombre d'écarts en haut passe de 145 029 701 à 144 923 310. Le premier extrait jusqu'à 7 212 inclus reculait de 107 pixels. Sur le parcours complet, le gain est de 106 391 pixels. Au même compteur, 7 200 passe de 15 405 à 15 403 et 7 210 de 18 723 à 18 725. Le plateau de 7 200 à 7 239 recule de 59 pixels cumulés. La correction est retenue pour le calcul démontré, les gains à phase égale et le gain net dans les deux parcours. La différence de cadence reste entière.

Les deux parcours cumulent 720 861 écarts de moins, exclusivement en haut. On compte 4 128 paires améliorées et 1 851 détériorées. Les plus grands reculs atteignent 121 pixels à 7 287 dans le puzzle et 547 à 3 764 dans le duel naturel. Aucune perte d'écran exact ni de paire exacte. Aucun gain de paire exacte non plus. Sur le puzzle, le compteur 6 632 reste la seule paire exacte en duel. Le résultat de victoire et le masque de résolution 00000004 sont conservés.

## Non-régression

Les six préfixes Linux et Win64 sous Wine hors réseau totalisent 35 456 compteurs par cible. Les empreintes SHA-256 des deux écrans concordent. Les journaux du jeu et les sauvegardes sont identiques aux références. Les quatre contrôles sans modification d'empreinte couvrent la boutique (7 078), l'éditeur (1 948), le courrier (1 580) et la leçon (6 750, référence du lot cadence). Les deux autres parcours sont mesurés en flux contre EUR avec vérification de GX_LCD_HASH et du tube en mémoire. Aucun fichier vidéo. Le lancement fenêtré gx-duel.exe --play, son désactivé, se ferme normalement après 1 692 images et quatre scènes, sauvegarde inchangée. Aucun test sur Windows physique.

Empreintes SHA-256 des exécutables de contrôle

- Linux, comparaison en flux `f1118020293d29658622ccba83fd882928c9de089df874fa96ac7da38c9e9fe5`
- Linux, contrôle par empreintes `1906754c1ce3091134b152a614ca433e6bc9ee512a84979f7f4efee796d54707`
- Win64, title-run `7a9380984ea3c69b064c47cafdd6cf6355511edee29ce93dda35c979b1cd0a68`
- Win64, gx-duel `aab18a6605280814bc325169c161864dde500137241dea7e4e748be57a1b1a71`
