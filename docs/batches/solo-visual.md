# Fidélité des écrans du solo EUR

Base ad7983463, branche audit/visuel-solo-ad7983463. Rendu 3b95df99c,
banc c6659380f. Le plateau reste visuellement distinct de la référence.
Les deux seules paires entièrement exactes dans les intervalles de duel
sont des images noires au démarrage (3273 et 6632).

## Méthode et limites

Le banc utilise des copies temporaires des supports locaux, les commandes
existantes et les appels normaux de title-run. Le duel de campagne part de
g085, contre le duelliste 41. La leçon, la boutique et le puzzle partent de
la première génération du dortoir. L’éditeur et la messagerie repartent de
l’achat sauvegardé par le jeu. Les entrées de ces cinq derniers tests, qui
commençaient au titre, sont précédées de 488 compteurs de démarrage. Aucun
résultat forcé, changement de graine ou ajout de données dans les supports.
Un essai préliminaire de puzzle utilisant par erreur le support de g085
et un autre utilisant la mauvaise origine temporelle ont été écartés.
Les empreintes des sources sont vérifiées avant chaque parcours retenu.
Le lot reprend les preuves existantes pour les 820 images de titre et
la reprise après les crédits. Les 44 chapitres ne sont pas certifiés visuellement.

L’oracle est le jeu EUR local de SHA-1
`1da50df7c210fae96dc69b3825554b9ce13b4f75` sous DeSmuME 2015
0.9.11 x64 NOSSE, cœur libretro SoftRasterizer à un cœur, CPU JIT
(blocs de 100), français, 256 × 192 par écran, haut puis bas, sans espace,
sans filtre ni saut d’image. Le convertisseur existant reference.frame
ramène le RGB565 du cœur à RGB555. Chaque différence de valeur sur un
pixel compte. Aucun décalage choisi par ressemblance, aucune tolérance.
Les deux parcours longs réemploient leurs captures EUR sur les différentes
versions du moteur. Les autres captures EUR ont des traces d’état identiques
entre les mesures retenues. Il s’agit d’un oracle émulé.

Le compteur de jeu lu à 0x021040e4 sert à programmer le prochain bouton
après retro_run. Les VBlanks sont conservés dans l’ordre. Le banc exige
une seule observation par compteur, un bouton, un compteur, un mode,
une étape et un état de scène identiques. Sur le plateau il exige en plus tour, phase,
LP des deux joueurs et état du générateur de duel identiques. Ce contrôle
ne garantit pas l’identité de toutes les files graphiques, des commandes
d’animation ou du contenu de la VRAM à l’instant du balayage.

Pour g085, 274 des 279 masques non nuls apparaissent au compteur prévu.
Les commandes attendues à 3810, 7043, 22305 et 36583 sont observées
à 3809, 7044, 22306 et 36584. Le compteur 49950 n’est pas observé et
le bouton prévu pour 49951, compteur répété, n’est pas émis. Ces cas
sont comptabilisés parmi les absences, répétitions ou écarts d’entrée.
La comparaison reprend uniquement sur les repères vérifiés. À 11739 et
53979, les LP ne concordent pas encore. Le jeu natif termine à 4100/0
au compteur 53979 et l’oracle à 53980. Les deux reviennent sur la carte
puis au dortoir. La séquence complète n’est donc pas une preuve d’identité
de chaque entrée du début à la fin. Les 127 boutons du puzzle, 95 de la
leçon, 101 de la boutique, 25 de l’éditeur et 20 du courrier concordent.

## Résultats

Linux et Win64 sous Wine hors réseau produisent les mêmes empreintes
SHA-256 sur chaque écran, les mêmes journaux après normalisation des fins
de ligne et les mêmes supports de sortie. Le contrôle porte sur 102 253
images natives par cible, démarrages inclus. Le tableau des scènes commence
à la première scène étudiée de chaque parcours et ne recompte pas les
préfixes d’accès pour les parcours courts. Certains retours sont communs.
Les intervalles détaillés de l’action sont inclus dans le duel.

| Parcours et compteurs inclus | Paires | Haut exact | Bas exact | Deux exacts | Premier écart, compteur et pixels haut / bas |
|---|---:|---:|---:|---:|---|
| g085, dortoir 692–2035 | 1 335 | 1 331 | 1 331 | 1 328 | 999, 20 782 / 0 |
| Carte 2036–2648 | 606 | 605 | 602 | 602 | 2048, 0 / 24 325 |
| Ordre 2649–3267 | 617 | 617 | 616 | 616 | 2652, 0 / 256 |
| Duel naturel 3268–55394 | 47 894 | 1 | 40 900 | 1 | 3276, 12 907 / 8 578 |
| Plateau 4211–4447 | 224 | 0 | 218 | 0 | 4213, 7 607 / 4 460 |
| Invocation 4448–4822 | 339 | 0 | 324 | 0 | 4448, 5 908 / 0 |
| Retour 4823–4944 | 118 | 0 | 102 | 0 | 4825, 13 785 / 13 341 |
| Puzzle, liste 6240–6626 | 385 | 385 | 385 | 385 | Aucun |
| Duel puzzle 6627–12933 | 6 100 | 1 | 1 192 | 1 | 6635, 13 205 / 8 578 |
| Retour liste 12934–14309 | 1 373 | 1 373 | 1 373 | 1 373 | Aucun |
| Leçon 6240–6749 | 507 | 507 | 506 | 506 | 6636, 0 / 1 345 |
| Boutique 6240–7077 | 833 | 447 | 829 | 447 | 6245, 1 302 / 5 376 |
| Retour boutique 8220–8297 | 76 | 73 | 75 | 73 | 8225, 1 302 / 5 376 |
| Éditeur 1192–1947 | 741 | 716 | 715 | 710 | 1201, 0 / 4 149 |
| Courrier 1241–1579 | 336 | 336 | 336 | 336 | Aucun |

Sur 85 958 compteurs dans 39 intervalles disjoints par parcours, le banc
retient 81 338 paires. Il exclut 2 360 compteurs absents, 2 250 répétés
(3 681 observations supplémentaires), quatre écarts de bouton, quatre de
scène ou compteur et deux d’état de duel. Les écarts de rendu lors de
ces exclusions sont inconnus. Le premier écart de chaque ligne concerne
la première paire différente sur 49 152 pixels par écran.

Le détail par intervalle figure dans [solo-visual.csv](solo-visual.csv)
et les empreintes des binaires, des entrées et des traces dans
[solo-visual-sha256.txt](solo-visual-sha256.txt). Les colonnes « avant »
reprennent la mesure de chaque parcours avant les corrections qui le
concernent. Ces mesures ont été effectuées par lots successifs, avec les
mêmes repères EUR pour chaque comparaison. Les compteurs non appariés
ne contribuent à aucun total de pixels.

Les paires exactes passent de 25 565 à 26 838. Le cumul de pixels
différents passe de 1 231 151 438 à 996 016 814 sur les deux écrans
(−19,1 %). Le haut s’améliore sur 49 451 paires et se dégrade sur
5 873, dont 5 730 en duel naturel et 143 en duel puzzle. Le bas
s’améliore sur 56 paires et ne se dégrade sur aucune. Aucune paire
précédemment exacte ne perd cette qualité. Le cumul dépend de la durée
des scènes et ne mesure pas une proportion de jeu validée.

## Corrections et travaux encore nécessaires

* Dans pc/texel.c, block décode les composantes des textures compressées
  4 × 4 sur huit bits avant pondération, puis préserve six bits pour
  la modulation et le mélange. Les indices directs ne lisent qu’une entrée.
  Sur le plateau à 4200, l’écart supérieur passe de 14 985 à 7 031 pixels.
  Une texture opaque de 8 748 échantillons passe de 645 écarts à zéro.
  Les surfaces translucides conservent des différences.
* Dans pc/raster.c, face avance les coordonnées de texture orthographiques
  en simple précision. L’ancien calcul indépendant atteignait exactement
  64 au milieu d’une portée de 88 pixels. L’accumulation donne 63,999985,
  conforme au texel de gauche observé sur EUR. Dans l’éditeur à 1260,
  les 114 écarts de la colonne 52 disparaissent. Pas de changement de
  l’interpolation en perspective, dont les essais n’étaient pas concluants.
* Dans pc/bg_banks.h, video_memory.c et video_transfer.h, l’adresse de
  fond de la banque C est distincte de l’atlas A+B pour les accès directs,
  les transferts et la lecture vidéo. À 6370, les 24 576 pixels noirs
  indus du haut de la boutique disparaissent. La première visite passe
  de 4 à 64 paires exactes avec cette correction puis à 447 avec
  l’interpolation orthographique. L’ouverture des paquets reste inexacte.
* Dans pc/scanout.c, bg, objects et scan échantillonnent la mosaïque
  par blocs de l’écran avant composition. Le fond seul fait passer les
  écarts cumulés de la leçon de 257 614 à 27 074 pixels, puis la mosaïque
  des objets à 1 345. L’unique image restante est à 6636. Aucun ajustement
  par scène ni par carte n’intervient dans le moteur.

L’invocation et son retour donnent 681 paires sur 734 compteurs. Le haut
passe de 15 042 432 à 9 095 727 écarts cumulés, avec 655 améliorations
et 26 dégradations. Le bas est exact 644 fois. À 4213 et 4825, le bas
EUR correspond au bas PC du compteur précédent. Ces images restent
comptées en échec. La cause exacte de publication entre VBlanks reste
à établir. Les écarts 3D persistent aussi sur des phases stables.
Le puzzle atteint la fusion à 8972, l’échange à 10408 et la victoire
à 12037. Le bas reste différent sur tout l’intervalle d’échange apparié.
La suite exige des preuves distinctes sur les listes 3D, l’éclairage,
la transparence, la cadence des transferts et les files du second écran.
Les mesures ne justifient pas de modifier les règles du duel.

## Reproduction

Depuis native, compiler les cibles title-run et visual-units de tests/title.mk.
Exécuter les deux visual-units, puis utiliser le répertoire de test contenant
direct, les ressources locales, build/reference/empty-eur.dsv et le chemin
Python de native/tests et native. Utiliser un dossier neuf par parcours.
Le premier appel compare Linux au cœur local en flux. Le deuxième calcule
les empreintes Win64 en mémoire et doit être lancé sous Wine hors réseau.
Le troisième vérifie les sorties et génère le détail.

```sh
python3 -B -m solo_visual host "$CASE" "$ROM" "$SAVE" "$OUT"
python3 -B -m solo_visual win "$CASE" "$ROM" "$SAVE" "$OUT"
python3 -B -m solo_visual report "$CASE" "$ROM" "$SAVE" "$OUT" --csv "$OUT/pixels.csv"
```

Utiliser disk avec g085, puis puzzle, lesson et shop avec t764.
Utiliser deck et mail avec le host.bin de shop. Aucun asset ni support
de jeu n’est distribué. Les tests de primitives couvrent grille, textures,
accumulation orthographique, séparation des banques et mosaïques BG/OBJ.

## Fenêtre

La version de distribution gx-duel.exe --play a repris en silence la
sauvegarde de victoire du puzzle sous Wine hors réseau, puis fermé
normalement après 1 692 images et quatre scènes. Aucun écart de commande
ni réécriture du support. Ce témoin contrôle l’entrée utilisateur.
Les pixels de fenêtre n’ont pas été capturés. Le client de duel_window.c
est fixe à 512 × 768 avec StretchDIBits et COLORONCOLOR. La souris
vise le demi-écran inférieur à partir de y = 384. Sur Windows physique,
vérifier le rendu à 100 % et 125 %, la restauration de fenêtre et le
changement d’écran, puis les quatre coins, le glisser et le relâchement
hors zone. Le redimensionnement libre n’est pas proposé par le style actuel.
Aucun test sur Windows physique ou console physique.
