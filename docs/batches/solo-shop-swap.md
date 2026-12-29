# Publication 3D pendant l'ouverture des paquets

Base d50a3b23e. Les mesures comparent les deux écrans RGB555 de 49 152 pixels au même compteur logique et avec les mêmes commandes du joueur. Aucun décalage d'image dans le comparateur. Les préfixes et sauvegardes sont ceux de solo-edges.md.

## Diagnostic

Sur la base, 220 images consécutives du déplacement en boutique, de 6 467 à 6 686, cumulent 3 041 257 pixels différents en haut. Le bas reste exact. À chacun de ces 220 compteurs, les positions, rotations et échelles des objets en service concordent entre l'état EUR observé et le port. Le défaut apparaît ensuite dans la sélection de la liste de dessin.

Le module isolé est construit à partir du paquet Fedora de DeSmuME 2015 af397ff3d1f208c27f3922cc8f2b8e08884ba893. Les empreintes des deux écrans aux onze repères de boutique sont identiques avant et après ajout des sondes dans gfx3d_glFlush, gfx3d_VBlankSignal et gfx3d_VBlankEndSignal. La comparaison finale utilise le module Fedora installé, sans sonde. Les écrans Linux du binaire final sont comparés en flux aux empreintes du rejeu mesuré avec cette référence.

À 6 529, les dix primitives diffèrent sur la seule translation X parmi les douze coefficients de vue et cinq attributs comparés par primitive. La dernière soumission EUR contient 25 648 contre 25 776 pour la liste qui alimentait le LCD natif. À 6 579, les valeurs sont 18 816 et 18 944. La dernière soumission EUR n'est pas encore celle du LCD. L'oracle reçoit le swap à la ligne 220, rend à la ligne 262 la liste déjà retenue au VBlank précédent, puis accepte la nouvelle liste à la ligne 192 du balayage suivant. Le même ordre est observé à 6 723, avec soumission ligne 224. Le port publiait immédiatement la liste dans G3_SwapBuffers. Il composait donc la couche 3D trop tôt.

## Portée de la correction

G3_SwapBuffers continue de fermer la liste de travail. pc_geometry_vblank conserve la soumission au VBlank natif. Pour les listes continues, pc_geometry_front présente les paramètres retenus au dernier VBlank jusqu'à la publication suivante. Les deux espaces de stockage existants sont réutilisés. Toute réécriture du stockage retenu invalide sa référence. La libération réinitialise également cet état. La cadence, les écrans 2D et les entrées ne changent pas.

Le port ne possède pas de copie historique de la VRAM. La publication différée est donc limitée aux listes non vides dont la séquence de commandes, le découpage en lots et les références de textures et palettes restent identiques. Une liste remplacée est reconstruite immédiatement comme auparavant. Ce choix conservateur ne prétend pas modéliser les transitions où la mémoire vidéo change de contenu à adresse identique. Un prototype qui retenait toutes les listes perdait notamment deux paires exactes lors du remplacement de ressources, à 1 201 dans l'éditeur et à 6 990 en boutique. Toutes deux sont conservées dans la version finale.

Le test synthétique check_geometry_publication vérifie deux soumissions successives de la même liste, la stabilité avant VBlank, le maintien sans nouvelle soumission, le remplacement de palette et de commandes et la libération. Il échoue avec la bibliothèque de base au remplacement prématuré de la couleur.

## Mesures de boutique

| Compteurs | Pixels différents en haut avant | Après | Images exactes en haut après |
|---|---:|---:|---:|
| 6421–6431 | 119 151 | 230 | 9/11 |
| 6467–6686 | 3 041 257 | 499 | 209/220 |
| 6765–6776 | 266 153 | 0 | 12/12 |
| 6786–6802 | 102 535 | 0 | 17/17 |

Le pic à 6 529 passe de 25 006 à un pixel différent. À 6 579, les 22 572 écarts disparaissent, de même que les 5 058 à 6 723. En boutique, 812 des 833 paires comparables sont exactes contre 544 auparavant. Les cinq compteurs répétés restent exclus. Aucune paire de boutique ne se détériore.

Empreintes SHA-256

- Sonde de publication EUR `b1d74cbcd955fd0eed28e6db2c552eaf21e6fcec0684e38715eabd511378e27c`
- Linux title-run `584d81b5f576b61d58e335e33c91aa0cc1f0e5deea3ffcdfcd58965ea7df5a0c`
- Win64 title-run `40266b3724de0a11e9bb1a58f16976379635839671b55d1fdff9ce893eac956d`
- Win64 gx-duel `726dce19c81463cb48906ce8882cbd2c024b235489cdfbb32f76df3fa7229479`

## Non-régression

Les quatre préfixes de title-run totalisent 15 656 compteurs par cible. Les empreintes des deux écrans concordent entre Linux et Win64 sous Wine hors réseau. Les journaux du jeu et les sauvegardes des quatre parcours restent identiques octet par octet à la base pour chaque cible. Les tests unitaires visuels passent sur les deux cibles. Le lancement fenêtré de gx-duel.exe --play sous Wine se termine normalement après 1 692 images, avec zéro désaccord signalé et une sauvegarde inchangée.

Le CSV retient 6 291 compteurs dans les intervalles mesurés. Les 92 absents, 114 répétés et deux écartés laissent 6 083 paires comparables. Les paires exactes passent de 4 144 à 4 413, avec 268 gains en boutique et un dans l'éditeur, sans perte. Les cumuls passent de 19 516 268 à 14 126 445 pixels différents en haut et restent à 2 252 828 en bas. Sur les quatre parcours, 1 168 paires s'améliorent et 48 se détériorent. Ces dernières proviennent du parcours du duel, sur des paires déjà différentes. Le plateau à 4 200 conserve 3 130 écarts en haut contre 3 144 précédemment. Aucun test sur Windows physique ni validation visuelle globale.
