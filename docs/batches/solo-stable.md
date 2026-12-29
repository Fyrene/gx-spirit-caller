# Interpolation des textures du solo EUR

Base locale `02e0d47db`. Le moteur de référence est le rendu logiciel de DeSmuME 2015 EUR, un cœur, résolution native sans filtre. Chaque écran compte 49 152 pixels RGB555. Ces chiffres ne valent pas pour une console physique.

## Cause et contrôle

Sur le plateau à 4 200, la surface de texture 0x71b07a00, de W constant 84 145 malgré la projection perspective, parcourt 64 texels sur 32 colonnes. Parmi 495 pixels visibles de la surface, 227 différaient. Le désaccord porte sur la sélection du texel voisin. Le pas flottant accumulé puis multiplié par W place les colonnes relatives 10 à 23 juste sous la frontière paire. À la colonne 13, le texel horizontal attendu est 25 et le port lisait 26. Les commandes et matériaux des 95 primitives ont été rapprochés dans le lot éclairage. L'alpha du texel visible vaut 31. Changer la fusion ne résoudrait pas cette sélection.

En boutique à 6 440, les 120 commandes de géométrie comparées concordent, ainsi que les dix matrices de vue, de projection et de texture et les attributs des dix primitives. La couleur initiale de la première primitive est implicite dans le flux EUR. Les trois pixels en écart ont un alpha de 31. Aux positions (100,72) et (111,151), V passe respectivement de 37,999997 à 38,000023 et de 115,999880 à 116,000046. Le troisième, (214,163), est à la frontière 128. L'essai limité à W constant laisse les trois écarts. L'incrément conjoint de U/W, V/W et 1/W en simple précision les résout tous.

Le changement concerne deux fonctions de `native/pc/raster.c`, face et fragment. La profondeur, l'éclairage, l'ordre, la modulation et le mélange conservent leurs calculs. Aucun décalage d'image, délai ou signal d'interruption rejoué. Deux rampes synthétiques dans check_span couvrent W constant et variable. La première échoue sur la base et la seconde échoue sur la version intermédiaire limitée à W constant. Les deux passent sur les deux cibles.

## Pixels différents à compteur identique

| Parcours | Compteur | Haut avant | Haut après | Bas avant et après |
|---|---:|---:|---:|---:|
| Plateau | 4199 | 5752 | 5494 | 0 |
| Plateau | 4200 | 5663 | 5405 | 0 |
| Plateau | 4448 | 4615 | 4366 | 0 |
| Boutique | 6440 | 3 | 0 | 0 |
| Boutique | 6510 | 16389 | 16389 | 0 |
| Boutique | 6650 | 12386 | 12386 | 0 |

Les deux derniers repères restent dans les statistiques de parcours. Ils sont impropres à isoler le rasteriseur car les dix matrices de vue divergent. La première translation X vaut 28 368 contre 28 240 puis 9 264 contre 9 120. La cadence autonome conserve la limite décrite au checkpoint précédent.

## Reproduction

Utiliser les entrées existantes de solo_visual avec g085 pour disk, la progression t764 pour shop et la sortie shop pour deck et mail. Les préfixes title-run font respectivement 5 050, 7 078, 1 948 et 1 580 images. Comparer les RGB555 Linux en flux et les empreintes des deux écrans Win64 sous Wine hors réseau. Les intervalles SCENES du CSV excluent les préambules. Seuls les compteurs uniques, aux entrées et repères logiques concordants, contribuent aux pixels et aux paires exactes. Les colonnes better et worse comptent les paires dont la somme des pixels différents diminue ou augmente.

Empreintes SHA-256 des exécutables contrôlés

- Linux title-run `66f1b1c1447da6aa6e81bf5318522e92c42c5354a50ab71e0850a06916c51768`
- Win64 title-run `b828535f1f5ca2bbf225dd1d879a65dd0e9ea0d9569bd8e12eb1334e292b69bd`
- Win64 gx-duel `de34de27e4f1d0d28931690f57682ae2b62f242e263a0d3abd295c611a7215d5`

## Résultat et limites

Sur 6 291 compteurs des scènes, 92 sont absents, 114 répétés et 2 exclus par état ou entrée. Sur 6 083 paires comparables, 4 047 puis 4 082 sont exactes, avec 35 gains en boutique et aucune perte. Le courrier conserve 336/336 et l'éditeur 717/741. Le haut passe de 24 117 410 à 24 024 952 pixels différents cumulés. Le bas reste à 2 252 828. Les écarts diminuent sur 1 523 paires et augmentent sur 223, dont 117 sur le parcours du duel et 106 en boutique. En boutique le total de pixels divergents reste inchangé malgré les nouvelles paires exactes.

Les 15 656 compteurs par cible ont les mêmes empreintes LCD entre les deux ports. Les journaux et sauvegardes des quatre parcours restent identiques octet par octet à ceux de la base pour chaque cible. Le lancement fenêtré Win64 sous Wine hors réseau par gx-duel --play ferme normalement après 1 692 images et quatre scènes, sans divergence signalée par le contrôle de reprise.

Aucun plateau jouable exact dans l'intervalle board (0/224). Le flux de commandes ne fournit pas les valeurs intermédiaires de chaque fragment de référence. Attribuer le solde à l'ordre, à la profondeur, à l'alpha ou à la modulation demanderait une trace ciblée des fragments concurrents avec leurs valeurs avant et après fusion. Les compteurs seuls ne permettent pas cette attribution. Aucune conclusion sur Windows physique ou la fidélité visuelle globale.
