# Comparaison EUR de 0b004dd12 à 34a5ddd1a

Cette branche séparée ne remplace pas le port stable. Le Makefile historique
référence encore des chemins disparus, dont func_0200197c.c (Text_LoadFontsTo).
Les commandes suivantes se lancent depuis native, en Bash avec Zig de la
branche stable, GCC, Wine, Python, NumPy et le cœur indépendant du README.
Le répertoire build/replay doit être neuf. Les ressources restent privées.

```sh
set -eo pipefail
export ROM="$(realpath ../../../orig/baserom_eur.nds)"
export TOOL="$(realpath ../../worker-win64/native/build/tool/ziglang/zig)"
mkdir -p build
mkdir build/replay
git -C .. archive bd704e19f -- src/main src/overlay000 src/overlay002 src/overlay005 src/overlay011 src/overlay012 src/overlay014 src/overlay018 config/eur include libs native gx-spirit-caller_eur.sha1 | tar -x -C build/replay
python3 -B host_scene.py --headers-only
python3 -B duel_audit.py --zig "$TOOL" --out build/raw34
(
  cd build/replay/native
  mkdir -p build
  python3 -B host_scene.py
  python3 -B duel_audit.py --zig "$TOOL" --out build/raw0
)
python3 -B upstream.py
export WINEPREFIX="$PWD/build/replay/native/build/wine-test" WINEDEBUG=-all WINEDLLOVERRIDES='mscoree,mshtml='
(
  cd build/replay/native
  export CC="python3 -B ../../../hybrid.py cc" ZIG="python3 -B ../../../hybrid.py $TOOL"
  make -s resources ROM="$ROM"
  make -s -j2 build/native build/gx.exe
  make -s bundle
  for c in title skip touch sea portrait crossing chapter; do
    for exe in native win64/gx.exe; do
      python3 -Bu tests/compare.py "$ROM" build/$exe "$c" >"build/run-$c-${exe##*/}.log" 2>&1
    done
  done
)
python3 -B verify_replay.py build/replay/native/build/run-*.log
```

Les rapports build/comparison associent module, adresse EUR et type.
Les classifications par jetons et les contrôles d’arité servent à trier
les risques. Les prototypes, les pointeurs et les accès indirects restent à
vérifier. Sur 269 unités C directement invoquées, le pilote compile 129
fichiers amont avec les en-têtes historiques et des alias -D, dont 99
renommés, 29 identiques et SysWork_GetWeekday après vérification de son
appel avec zéro. Les 116 modifiés restants, 24 regroupés et les adaptations
générées restent historiques. Voir les deux fichiers provenance.tsv dans
build/replay/native/build/*-comparison. Un échec de compilation arrête le test.
Les empreintes viennent des exécutions de référence indépendantes sur la
branche stable. Conserver tout journal divergent avant de relancer un cas.

## Carte avec les nouveaux en-têtes

```sh
make -f map_probe.mk probe probe-win ZIG="$TOOL" ROM="$ROM"
for arch in arm-freestanding-eabi x86_64-windows-gnu; do
  "$TOOL" cc -target "$arch" -std=c11 -I../include -I../libs/nitro/include -I../libs/runtime/include -S layout_probe.c -o build/layout-$arch.s
  grep -A8 '^layout:' build/layout-$arch.s
done
```

Le test Windows nécessite libLLVM-22.so. LLVM élimine les fonctions sans
chemin depuis main dans cette sonde seule, avant la liaison COFF. Linux
utilise les unités séparées et UBSan. Les deux tests partagent un objet
MapScene hôte et évitent l’hypothèse de contiguïté des deux tables de
dimensions. MapWork passe de 0x624 à 0x760 octets, view de 0x264 à 0x384,
hitMap de 0x290 à 0x3b8 et MapPerson de 0x28 à 0x38.

Le test lit les six chemins à partir de 0x021d38e8 dans l’overlay 11 EUR.
Il regroupe en une seule table les symboles contigus de la DS. Les fonctions
C d’origine Ov011_LoadHitMap et Ov011_FreeHitMap remplacent puis libèrent
les blocs, avec un compteur des allocations vivantes. GraphicsFile_FindBlock
et GraphicsFile_GetBackgroundTiles sont compilées directement. map_bgdt.c
préserve les pointeurs dans les deux accesseurs déclarés int sur la DS.
Le test compare les empreintes FNV-1a des 1 376 256 valeurs de collision
avec un décodage Python distinct des données brutes (quatre bits utiles sur
l’île). Il couvre les deux tailles d’entrée, 2 et 4 octets. Ce contrôle des
données ne valide ni le rendu visuel ni le changement de vue complet.

## Inventaire incrémental et stockage partagé du duel

Depuis native avec les variables ci-dessus, utiliser un préfixe Wine privé.

```sh
export ZIG="$TOOL" WINEPREFIX="$PWD/build/replay/native/build/wine-test"
make -f duel_probe.mk fx fx-win shared-inventory
make -f map_probe.mk probe probe-win
```

Le relevé écrit dans build/shared34. Le cache conserve par objet les
diagnostics, les options, les empreintes du compilateur, du COFF, du source
et des dépendances effectivement lues. Il faut partir d'un autre répertoire
de sortie si l'ordre de recherche des en-têtes change par ajout d'un fichier
masquant un ancien chemin. Les échecs sont recompilés. La limite est de six
tâches, réduite selon les processeurs accessibles et la mémoire disponible
(768 Mio par tâche après une réserve de 2 Gio). Le temps de timing.json
comprend les liaisons et les diagnostics, hors préparation et tests.

Sur le lot témoin de 4 712 compilations, 20,71 s à froid et 7,26 s au second
passage, 4 559 objets réutilisés. Les deux résumés JSON, remaining.tsv et
abi.tsv sont identiques au témoin sans cache. Sur 54 structures communes
examinées par Clang, 20 diffèrent. build/layouts.tsv résume les champs et
les deux fichiers types-*.txt donnent les positions détaillées. Les neuf
structures du duel et de la bataille ont les mêmes dispositions sur les
deux cibles. Les champs entiers qui transportent des adresses restent à
traiter appelant par appelant.

La table BSS privée de 15 404 octets reprend 113 étiquettes vérifiées avec
symbols.txt, les réservations originales et les limites des dix blocs de
l'initialisation. Les tests utilisent les fonctions C de remise à zéro,
de copie, d'ajout en tête de paquet et de comptage au cimetière pour les
deux joueurs. Le chemin SDK 34 vérifie les signatures mémoire et sert
également à la recherche de chemin. Le test de carte bloque puis ouvre
une diagonale artificielle de quatre cases, en plus des vingt trajets réels.

Les imports directs passent de 500 à 395. Après résolution transitive,
523 deviennent 527 avec les signatures mémoire et la division, puis 425
avec le stockage. Les unités C supplémentaires intégrées automatiquement
passent de 835 à 887, dont 529 sans alerte détectée. La liaison reste en
échec et 466 appels sont suspects selon le contrôle partiel des signatures.
Ces objets de diagnostic ne sont pas installés dans le jeu.

## Parcours de l'île

Après la préparation de build/replay ci-dessus, conserver ZIG, TOOL, ROM
et WINEPREFIX absolus. Le chemin de comparaison nécessite les captures
indépendantes de tests/island_reference.py, à produire une seule fois avec
la ROM EUR et le cœur de test, hors du jeu.

```sh
export GX_CC_CACHE=1
test -f build/reference/empty-eur.dsv || python3 -B tests/empty_backup.py "$ROM"
test -f build/reference/zoom.npy || python3 -B tests/zoom_reference.py "$ROM"
test -f build/reference/centre.npy || python3 -B tests/centre_reference.py "$ROM"
make -f island.mk -j3 navigation build/island-x86_64-linux-gnu.obj build/island-x86_64-windows-gnu.obj
(
  cd build/replay/native
  export CC="python3 -B ../../../hybrid.py cc"
  export ZIG="python3 -B ../../../hybrid.py $TOOL"
  make -j2 -f ../../../replay_island.mk build/island build/win64/island.exe
)
for exe in build/replay/native/build/{island,win64/island.exe}; do
  python3 -B tests/island_route.py "$exe" 0
  python3 -B tests/verified_frames.py "$exe"
done
python3 -B tests/island_route.py build/replay/native/build/island 1
python3 -B tests/island_route.py build/replay/native/build/island 0 17
```

Les deux exécutables ont franchi le choix de zone et atteint la fin du
trajet 2 vers 1 (408 730 unités fixes). Le choix alternatif atteint le
compteur 105 au lieu de 79 à l'image 11 806. Avec une confirmation retardée
de 17 images, le compteur 79 est atteint à 11 823. Au premier jalon de
navigation, arrêt explicite à 12 700, Ov011_SpendPathTime. Sept séquences
antérieures exactes sur chaque cible. Sur les 41 paires de 12 613 à 12 653,
les deux exécutables produisent les mêmes images, avec 214 323 différences
de pixels cumulées en haut et 224 923 en bas face à la référence. Premier
écart en haut à 12 646 et en bas dès le début de cette fenêtre. Le rendu
des personnages, des effets et du zoom reste incomplet.

## Contrôles étendus de la branche expérimentale

Le relevé shared-inventory inclut maintenant CardEffect et deux tables
associées. 23 dispositions sur 57 diffèrent. Une entrée CardEffect de 24
octets sur ARM en occupe 48 sur Windows. Le contrôle ABI accepte les noms
uniques de l'index EUR, avec 763 appels suspects sur 12 577 et 514 unités
ajoutées sans alerte détectée. Le périmètre précédent ne reconnaissait
que les noms numériques. closure/abi-priority.tsv classe les signatures.

Les tests fx et fx-win isolent aussi les quatre tables d'effets, sans
lier ce montage de test dans le jeu. Les 1 706 recherches utilisent
func_ov002_02257464 et les 634 références de sélection de cible sont
comparées aux relocalisations EUR. Le banc ne lie que deux fonctions de
sélection (Desert Sunlight et Mind Haxorz) via trois appelants adaptés
dans build. Les autres adresses non nulles provoquent un arrêt si appelées.
Les signatures des consommateurs de ces trois appelants restent à traiter.

Le parcours normal de l'île exécute désormais Ov011_UpdateGoal jusqu'au
passage de zone, Ov011_SpendPathTime, le défilement et la matrice de zoom.
Les primitives de calcul du temps, du chemin et de la matrice sont issues
du C original. La valeur du temps passe de 0 à 8. Arrêt à 12 725 sur
l'ouverture de la zone. Les cinq vraies grilles EUR sont testées séparément
de leur entrée au premier bâtiment (97, 83, 110, 82 et 82 images).
Pour le parcours de l'île, préparer aussi la suite de la référence avant
les commandes island_route.py et réutiliser la référence d'état existante.

```sh
test -f build/reference/empty-eur.dsv || python3 -B tests/empty_backup.py "$ROM"
test -f build/reference/zoom.npy || python3 -B tests/zoom_reference.py "$ROM"
test -f build/reference/centre.npy || python3 -B tests/centre_reference.py "$ROM"
for exe in build/replay/native/build/{island,win64/island.exe}; do
  python3 -B tests/island_route.py "$exe" 0
done
python3 -B tests/compare_island.py ../../worker-win64/native/build/reference/structure-state.npy
```

Le dernier contrôle strict retourne 1 tant que la parité est incomplète.
Le résultat par image figure dans build/island-compare.tsv. Sur les 112
paires, le compteur de script et la vue concordent, mais le champ spot
diffère dès 12 613, le défilement vertical à 12 631, le changement de
phase à 12 645 et le zoom démarre une image trop tôt. 17 images du haut
et 110 du bas diffèrent. Sur les 41 premières, le bas passe à 180 009
écarts cumulés. Le haut reste à 214 323. Aucun pixel de référence ne
participe à la construction du rendu.

La grille initiale utilise maintenant le même propriétaire que le trajet
sur l'île, avec vérification de l'adresse de l'allocateur et des 512
compartiments du chercheur. La sélection est encore partielle en zone.
Le masque et la grille proviennent des fichiers EUR. Ov011_FadeHighlight
fait sortir le script de son attente. Le champ de zone concorde désormais
jusqu'à 12 630 inclus et ne diffère que sur trois images. Le rendu reste
inchangé, y compris les écarts sur les 112 paires. Les sept séquences
historiques sont exactes sous Linux et Wine.

Pour reproduire la même analyse de dépendances sur la carte que sur le duel,
avec les en-têtes courants et le cache séparé par cible, lancer

```sh
python3 -Bu duel_audit.py -j 6 --root ../src/overlay011 --out build/area34 \
  --include ../include --include ../libs/nitro/include --include ../libs/runtime/include \
  --zig "$ZIG" --closure --sdk-support host_fx.c --support mi34.c runtime_div.c
```

54 unités sur 57 compilent. Sur 314 imports directs, 83 trouvent un
fournisseur au premier lot. Dix passes ajoutent 667 unités dont 321 sans
alerte détectée. Il reste 396 imports transitifs et 77 alertes de signature
sur 1 171 appels. Ce relevé sert au diagnostic, sans ajout automatique au jeu.

La sélection du décor utilise ov011_picture.c, gOv011_SpotPictures.c et
la recherche de couleur de ov011_places.c. Le chargement vérifie les 80
octets des décors par rapport à la ROM et les 13 couleurs des cinq zones,
y compris le cas absent. Les 48 indices des bâtiments sont lus sans
importer les pointeurs 32 bits du modèle 3D. Le parcours teste le port
maritime, sans prouver tous les états possibles des bâtiments. Les sept
empreintes et les écarts des 112 paires restent identiques après le retrait
du calcul manuel.

## Cycle de compilation

Dans le sous-shell de compilation de l'île, activer le cache par
`export GX_CC_CACHE=1`. Pour mesurer même si les exécutables sont à jour,
ajouter `-W ../../../replay_island.mk` à make. Le pilote compile chaque
unité séparément puis refait la liaison dans l'ordre des arguments. Les
diagnostics, la provenance et timing.json se trouvent dans le sous-dossier
cache de chaque répertoire *-comparison. Lancer sans la variable pour
comparer ou après changement de configuration système ou ajout d'un
en-tête qui en masque un autre. Le cache vérifie les dépendances connues.

Mesure des deux cibles ensemble avec -j2, après préparation des ressources,
de l'objet de carte et des archives de navigation, hors tests. Les caches
internes de Zig et du système restent en place. Temps mural sans cache
du pilote 6,345 s, puis 6,411 s au remplissage et 0,566 s à chaud avec
387 objets réutilisés par cible. Trois compilations simultanées par cible
au maximum, réduites selon la RAM et les processeurs disponibles.
Le binaire Linux est identique. La disposition du PE diffère entre les
deux modes de compilation. Les sept séquences passent dans les deux modes
et les 112 paires suivantes présentent les mêmes écarts sous Wine et Linux.

Sur les 523 imports du premier relevé du duel, 120 disparaissent et
22 apparaissent. Les 425 restants comprennent 126 données assembleur,
102 données EUR sans fournisseur, 157 échecs de compilation, 21 symboles
du runtime, 8 routines ARM, 7 références à une autre banque ou overlay,
3 éléments hors C et un symbole non indexé. Les diagnostics se trouvent
dans build/shared34/closure/remaining.tsv.

## Personnages et file de sprites

Le parcours utilise les animations des banques réellement chargées dans
map.c. Les pointeurs de contrôle historiques restent opaques pour ov011.
Ov011_MovePlayer, Ov011_SortPeople et Ov011_DrawPeople tournent à chaque
mise à jour. Le curseur et les figures partagent la file du moteur principal.
La scène envoie et vide cette file après le dialogue. Sans cette propriété
commune, la fermeture du choix libérait le rappel à 11 806.

Les sept séquences Linux et Wine restent exactes. Sur les 112 paires de
l'île à partir de 12 613, le total des écarts en bas passe de 1 446 705
à 1 431 658, dont 166 272 sur les 41 premières. Le haut reste à 651 035.
À 12 613 les 260 pixels changés correspondent à la référence, mais à
12 661 seuls 43 sur 426 correspondent. Le décalage du déplacement reste
à résoudre. Les lectures des deux surbrillances coûtent 295 676 et 265 636
ticks estimés, chacune sous le seuil de 560 190. Aucun délai ajouté.
Les branches d'icônes des duellistes et d'apparition restent à valider.

## Placement et générateur partagé

placement.py adapte cinq unités par déclaration de données. Les autres
fournisseurs utilisent les types et les appels EUR. La sauvegarde, le
générateur du répartiteur et les tables scalaires du fichier placement.bin
alimentent Area_PickDuelists, la grille et Ov000_UpdateAmbience. Les requêtes
audio ne jouent pas de son. Le minuteur est remis à zéro avec l'état de
script à chaque chargement de l'overlay, et Ov011_UpdateAmbience arrête
les sons ambiants quand le scénario le demande.

Après la compilation et les deux essais island_route.py redirigés vers
build/route-linux.log et build/route-wine.log, exécuter

```sh
(
  cd build/replay/native
  export CC="python3 -B ../../../hybrid.py cc" ZIG="python3 -B ../../../hybrid.py $TOOL"
  GX_CC_CACHE=1 make -j2 -f ../../../replay_island.mk build/placement-test build/win64/placement-test.exe
  (cd build && ./placement-test)
  (cd build/win64 && wine placement-test.exe)
)
test -f build/reference/people.npy || python3 -B tests/people_reference.py "$ROM"
python3 -B tests/compare_people.py
```

Le banc isolé travaille en mémoire. Les 112 couples jour et tranche horaire
du chapitre 2 partie 1 produisent 884 affectations sur les deux cibles,
avec un maximum de 13 dans l'ensemble des zones et bâtiments. Les contrôles
de table, de lecture croisée et de libération sont actifs en mode optimisé.
Lors des deux chargements du parcours normal, la référence confirme zéro
affectation. Ce test ne prouve donc pas le dessin de plusieurs adversaires.
Les états aléatoires avant et après ces deux placements correspondent.
Le contrôle strict des 3 085 observations retourne 1. La seule différence
est à 230, car le placement finit à 231 dans la référence. Sept séquences
visuelles exactes sur les deux cibles, écarts de l'île inchangés.

### Passage au Centre et chapitre 2

La nouvelle exécution remplace l’arrêt à 12 725. La vue de zone lit les
masques à quatre octets et charge trois bâtiments. La marche de 97 images
vers l’Académie fait passer l’heure de 8 à 34. Le chapitre 2 utilise
func_02013b4c avec 96 cas de test indépendants de la trace normale.
CH02_1_0 et CH02_2_0 sont chargés avant 15 000 sur Linux et Wine.
Les sept séquences de référence restent exactes sur chaque cible.

À entrées identiques, les deux cibles concordent sur les 388 paires
de 12 613 à 13 000. La comparaison stricte à la ROM reste en échec.
168 images en haut et 382 en bas diffèrent. Premier écart d’état à
12 631, premier écart de compteur à 12 861, cinq images en avance.
Sur la plage historique de 112 images, les écarts cumulés en bas passent
de 1 446 705 avant les acteurs à 1 398 917, avec 651 035 en haut.
Le relevé aléatoire étendu diffère sur 8 des 3 210 observations,
à 230 puis de 12 725 à 12 731. Les deux comparateurs sortent avec 1.

### Retour au dortoir et tests de la chambre

Le parcours normal conserve les entrées jusqu’à 15 000 et prolonge les
appuis sur A tous les 90 ticks. Le sélecteur de décors C de l’overlay 0
lit les variantes de sauvegarde et d’heure. La cible navigation produit
story-card.bin à partir de card.bin avec 27 ressources supplémentaires.
Le PE et Linux traversent CH02_3_0, la zone ouest et CH02_4_0.
Ov011_PutPlayerAtRedDorm place le joueur à (216, 228). Après 19 091 paires
émises, le répartiteur demande l’état 6, banques 12 et 1. Le test vérifie
cet arrêt explicite de code 11. Aucun menu du prototype ne prend la suite.
La comparaison indépendante de la carte se termine toujours à 13 000.

Les commandes suivantes supposent la préparation du parcours précédent.

```sh
make -sj2 -f scene_probe.mk check input
make -s -f scene_probe.mk inventory
make -sj2 -f duel_probe.mk fx fx-win
make -s -f duel_probe.mk shared-inventory
```

Le contrat de scène conserve un identifiant de tas de 32 bits et une
table de fonctions de taille hôte. Les trois propriétaires x64 contiennent
un allocateur de 24 octets à l’offset 112. La carte vérifie ce membre
dans une seconde unité. Les sondes testent les trois propriétaires
isolément. Elles ne valident pas les appels SDK extérieurs à ces scènes.

overlay_paths.py vérifie chaque adresse des tables de chemins contre les
relocalisations du module. Les tables de l’overlay 0 restent identiques
octet par octet après cette vérification. La chambre possède 43 chaînes et
quatre tables reconstruites avec des pointeurs natifs. room_abi.py remplace
deux accès hors objet par leurs champs correspondants dans une copie de
compilation. La sonde conserve les fonctions originales atteignables depuis
la saisie, le masque, le chargement du fond et des surbrillances. Elle
contrôle les requêtes de son sans produire d’audio. Les couleurs sont
comparées au décodage Python des neuf couches privées. Ce contrôle de
données ne mesure ni le résultat composé, ni le timing de la console.

Avec l’overlay 0 résident, le relevé COFF donne les résultats suivants.
La colonne des imports finaux inclut les dépendances nouvellement exposées.

| Module | Unités compilées | Imports directs | Unités ajoutées | Imports finaux |
|---|---:|---:|---:|---:|
| Carte | 56/57 | 343 | 920 | 404 |
| Chambre | 16/16 | 143 | 833 | 246 |
| Académie | 20/20 | 147 | 834 | 286 |

L’unité restante de la carte est le constructeur en assembleur ARM
sinit_ov011_021d3620.c. La chambre passe de 175 à 143 imports directs
avec les chemins. La recherche de fournisseurs dans la banque résidente
élargit le corpus. Les 246 imports restants ne sont pas tous nécessaires
au démarrage. Les écritures de registres, la caméra, les scripts et les
ressources des sprites demandent encore une intégration réelle.

Côté duel, les tests exécutent Duel_GetDeck, Duel_SetDeck,
Array_RemoveDuplicates et deux calculs d’animation sur les primitives
partagées. Les 1 056 plages de copie incluent les adresses impaires.
Le nombre d’imports passe de 425 à 423 pour 887 unités ajoutées.
Le contrôle des signatures signale 768 appels sur 12 591, contre 763
sur 12 577. Aucune de ces mesures ne prouve qu’un duel peut se jouer.

### Entrée dans la chambre sur 34a5ddd1a

Après les deux parcours island_route.py consignés dans build/route-linux.log
et build/route-wine.log, comparer les sorties avec la capture DeSmuME privée.
La capture requiert la ROM EUR, uniquement si les fichiers manquent.

```sh
test -f build/reference/dorm-hash.npy || python3 -B tests/dorm_reference.py "$ROM"
python3 -B tests/compare_dorm.py
```

Le gestionnaire original de la banque 12/1 initialise la chambre à partir
de l’image 19 091. Les cinq couples étape/résultat correspondent à la
référence sur Linux et Wine. À 19 095, l’étape passe de 0 à 1. L’appel
suivant s’arrête explicitement avant Ov012_StartRoom.
Le test strict renvoie encore 1. Sur 6 095 images depuis 13 001, 1 258
diffèrent en haut et 6 085 en bas, dont les cinq de l’entrée. Le compteur
du script diffère 114 fois sur 6 090 images de carte. Les sept séquences
antérieures restent exactes. Les tests G3D couvrent les matrices et les
allocateurs de textures et palettes. Le rendu 3D complet reste à faire.

### Caméras, courrier et commandes de matrices

La cible placement-test utilise event.bin et routes.bin pour charger la
table trigonométrique et la matrice d’Hermite. Elle exécute Ov012_InitCameras,
les 32 points de la courbe, 4 096 pas avec un minuteur de test et le nettoyage.
Elle vérifie les quatre accès au courrier sur les 80 positions circulaires.
Ces appels restent isolés tant que le chargement de la chambre est incomplet.

Les cibles fx et fx-win vérifient G3_MultMtx33, G3_MultMtx43 et
G3X_GetVectorMtx en mode position et vecteur. La file synchrone accepte
les deux commandes de matrices et refuse les modes non pris en charge.
Le relevé shared-inventory final donne 416 imports restants, 887 unités
ajoutées et 768 appels suspects sur 12 601. Deux unités précédemment
ajoutées utilisent désormais les ports natifs. La mesure à chaud est
de 4,77 s avec 4 611 réutilisations et 148 compilations, six tâches.

### Chambre et premier rafraîchissement

Après la construction des deux exécutables et de placement-test selon
la procédure ci-dessus, depuis native avec ZIG défini dans le shell

```sh
make -s -f scene_probe.mk room-imports
python3 -B tests/island_route.py build/replay/native/build/island 0 >build/route-linux.log
python3 -B tests/island_route.py build/replay/native/build/win64/island.exe 0 >build/route-wine.log
python3 -B tests/compare_dorm.py
```

Ov012_StartRoom utilise la fenêtre, les scripts et les transferts de
palettes du VBlank. Les 99 symboles liés et l’import dynamique ne
garantissent pas la fidélité. Le chargement groupé rend la main au
moteur avant la fin des lectures simulées par la couche fichiers.
L’état passe à 2 et le résultat à 0 dès 19 096. La référence modifie
le résultat à 19 108 et l’étape à 19 115. Les deux cibles s’arrêtent
explicitement à 19 114 avant Ov012_UpdateRoom. Sur 6 113 paires
comparées depuis 13 001, 1 258 images du haut et 6 085 du bas
diffèrent. Les 18 dernières paires concordent pendant le chargement.
La comparaison stricte échoue donc malgré sept séquences antérieures
exactes sur chaque cible.

### Lectures suspendues au fil du chargement

Le banc de placement vérifie trois cycles courts et longs par cible.
La pile native de chargement (fibre Windows ou ucontext Linux) rend
la main à chaque intervalle vidéo traversé au cours des ouvertures,
lectures, attentes et décompressions. Le premier appelant est la
chambre. Aucun délai propre au lieu. À entrées inchangées, le
résultat passe à zéro à 19 107 au lieu de 19 096 (référence 19 108).
L’étape change à 19 113 (référence 19 115). Sur les 23 observations
avant arrêt, les désaccords passent de 12 à 1 pour le résultat et
de 18 à 1 pour l’étape. La dernière image manquante à 19 114 reste
hors comparaison. Les écarts visuels précédents restent identiques.

### Mise à jour et scripts de chambre

Le test island_route sans variante atteint sa limite de 25 000 images
sur chaque cible. Les entrées n’ont pas changé. Ov012_UpdateRoom lance
CH02_5_0 à 19 129 et revient au choix d’objet à 19 133. Le bouton A
seul ne sélectionne rien tant que l’objet est nul. Le compteur de
scénario et l’étape interne figurent dans les lignes room-local.
La sortie reste à raccorder. Les 7 500 paires couvertes par la référence
comptent 2 645 différences en haut et 7 472 en bas. Dans la chambre seule,
1 392 sur 1 410 images diffèrent pour chaque écran, deux étapes et un
résultat diffèrent. Les 4 499 paires supplémentaires ne sont comparées
qu’entre hôtes.

Les unités de préparation d’événement, d’école et de retour utilisent
la même sauvegarde que la carte. Le répartiteur d’événements et le
lecteur d’identifiant de duelliste viennent désormais du nouveau main.
Quatre unités spécialisent l’identifiant en entier sur les deux côtés
des appels. Le test isolé couvre 95 enregistrements, 336 conditions et
le cas du duelliste 47. Le tableau de 94 chapitres et les 15 noms de
scripts sont relus depuis les données et relocalisations EUR. Les
fonctions originales trouvent 367 scripts sur 1 410 requêtes en fin
de scénario. Cela ne valide ni leur exécution ni un duel.

### Sortie par la porte

```sh
test -f build/reference/door.npz || python3 -B tests/door_reference.py "$ROM"
python3 -B tests/door_route.py build/replay/native/build/island
python3 -B tests/door_route.py build/replay/native/build/win64/island.exe
python3 -B tests/compare_door.py
```

La variante poursuit les 25 000 images par Haut puis A cinq images
plus tard. La capture indépendante vérifie les 1 410 paires communes
avec le premier relevé de chambre. Les deux hôtes exécutent la libération
d’origine, la fin de la table et la branche 6 du répartiteur. Ils reviennent
sur la carte et atteignent le compteur 45 de CH02_6_0 à 25 499.
La dernière image de chambre est 25 052 contre 25 051. Les hôtes sont
identiques sur les douze paires échantillonnées. Onze paires divergent
de la référence. À 19 200 les écarts sont de 15 698 pixels en haut et
722 en bas.

### Commandes d’écran du duel

Le prototype à quatre entiers de ov002_core.h est appliqué à la seule
définition du répartiteur dans build/screen-abi. Le corps d’origine
reçoit à nouveau ses trois mots dans Args. Les 110 appelants précédemment
signalés ne sont pas modifiés. Le relevé shared-inventory mesure
658 appels suspects sur 12 601, contre 768. La liaison brute passe
de 416 à 391 imports pour 887 unités ajoutées. Les 25 définitions
supplémentaires sont des étiquettes des deux plages BSS vérifiées.
La zone Menu en C++ reste distincte. Aucune garantie de compatibilité
des autres vues sur ces mêmes octets. Mesure sur six tâches en 4,77 s
avec 4 610 réutilisations et 149 compilations.

Les cibles fx et fx-win lient les modules LLVM des appelants complets
Ov002_CommandStartDuel et Ov002_CommandShowAttackSelection avant
élimination des branches inaccessibles. Elles vérifient les commandes
1, 9 et 36, deux conditions d’attente, les deux joueurs et les lectures
croisées de la mémoire du plateau. Le répartiteur général contient
encore des conversions de pointeurs et des dépendances manquantes.
Cette spécialisation reste réservée aux tests.

### État de fenêtre et origine des objets

Le chargeur de fenêtre transmet trois mots de contrôle et les pointeurs
des icônes au moteur de texte. Les listes de sprites émises par la file
emploient la limite de 128 octets indiquée par DISPCNT. Les listes
chargées directement par le gestionnaire OAM gardent leur format.
Appliquer le mode aux deux sources faisait échouer chapter et crossing.
Après correction les sept séquences sont exactes sur les deux cibles.
À 19 200 les différences passent de 15 698 à 170 en haut, de 722 à
325 en bas. Les étapes internes divergent sur 5 des 5 957 observations
communes, le compteur sur 3. La sortie reste une image tardive et
les grandes différences au retour sur la carte persistent.

### Données de cartes et décision de l’IA

Les tests fx et fx-win chargent les 3 040 index et 1 460 propriétés
privés. Les deux tables sont lues à travers les fonctions originales
Card_GetIndex et Card_GetData. Huit requêtes sont vérifiées sur tous
les identifiants. Le propriétaire de test ne couvre pas les autres
champs de CardData.

La recherche de cibles utilise quatre callbacks issus des 1 706 lignes.
La fermeture des dépendances de func_ov002_021ec094 comprend 19 unités
d’overlay. Le test vérifie les trois cartes partageant ce callback, les
deux côtés, la présence d’un équipement, le bit de blocage, l’immunité
et la réponse d’IA de Collected Power. Les fonctions non liées restent
des erreurs explicites. La recherche privée garde ses lignes de 24 octets
distinctes des tables C élargies.

Le relevé shared-inventory inclut désormais ces variantes. Les imports
passent de 391 à 393 avec deux dépendances du runtime de diagnostic.
La vérification croisée des symboles COFF traite aussi la notation
dllimport de l’éditeur de liens. Les alertes remontent de 658 à 685
sur 12 599 appels car plusieurs appelants convertissent encore le
pointeur de requête en entier. 887 unités ajoutées, 4 609 réutilisations,
150 compilations en 5,60 s sur six tâches. Aucune validation globale
du duel ne se déduit de ce relevé.

### Retour du dortoir
Depuis native avec le préfixe Wine habituel, les trois exécutions partent du démarrage.
Les commandes 21 et 25 passent par Ov000_CmdSetBg et Ov000_CmdWaitBg.
La banque 13 reste bloquante. Le test compare uniquement le compteur du script,
pas le rendu. Il renvoie 1 dès qu'un écart existe.

```sh
python3 -B tests/after_door.py ../../../orig/baserom_eur.nds >build/after-reference.log
python3 -B tests/after_door.py build/replay/native/build/island >build/after-linux.log
python3 -B tests/after_door.py build/replay/native/build/win64/island.exe >build/after-wine.log
python3 -B tests/compare_after.py build/after-{reference,linux,wine}.log
```

### Retour sur la carte et première rencontre

Depuis native, conserver les variables ROM, TOOL et WINEPREFIX définies plus haut.
Les fichiers de référence exigent le dump EUR local et le cœur de test indépendant.
Une sauvegarde vierge est copiée pour chaque démarrage. Le port utilise uniquement
les entrées physiques du test. Ne pas inclure les fichiers générés dans Git.

```sh
test -f build/reference/empty-eur.dsv || python3 -B tests/empty_backup.py "$ROM"
test -f build/reference/walk.npz || python3 -B tests/walk_route.py "$ROM"
python3 -B tests/walk_route.py build/replay/native/build/island
python3 -B tests/walk_route.py build/replay/native/build/win64/island.exe
python3 -B tests/compare_walk.py
```

La comparaison stricte échoue encore. À ca6398566, les coordonnées et la phase
concordent sur les 121 images du mouvement. Sur les 652 échantillons incluant
la chambre, 30 divergent. À 42 650, 8 912 pixels diffèrent en haut et 166 en bas.
Le second fondu suit noFade. Le radar utilise la durée déduite des métadonnées
ADPCM, sans sortie sonore. Les trois départs natifs 42 547, 42 594 et 42 635
sont à comparer à 42 547, 42 597 et 42 641 sur la référence.

```sh
python3 -B tests/meet_route.py "$ROM" >build/deck-reference.log
python3 -B tests/meet_route.py build/replay/native/build/island >build/flags-linux.log
python3 -B tests/meet_route.py build/replay/native/build/win64/island.exe >build/flags-wine.log
python3 -B tests/compare_meet.py build/deck-reference.log build/flags-linux.log build/flags-wine.log
```

Les deux lancements natifs renvoient 11 à l’appel du module 3 depuis l’état 52.
Le comparateur vérifie la demande et les onze mots de préparation du duel.
Il signale séparément les écarts intermédiaires. Sur 757 images, 64 écarts
de position ou de phase dès 42 706 et 12 de compteur dès 42 903.
Ce test ne qualifie ni les pixels ni le fonctionnement du duel.
Le script U69_S0000_FASTINP passe par les commandes 38 et 39 de la VM.
Les textes, la caméra, les décisions et les règles restent dans les unités C.
La lecture de fichier et les transferts graphiques passent par les services
hôtes. La représentation des identifiants de fichier et la copie de 32 octets
du script dépendent de l’ABI EUR. La remise de carte reste bloquante.

### Compilation complète des unités C du duel

Depuis native avec ROM, ZIG et WINEPREFIX définis comme ci-dessus.

```sh
make -s -f duel_probe.mk width-report
make -s -j2 -f duel_probe.mk fx fx-win
```

Le premier objectif construit le témoin dans build/pre-width puis le lot
dans build/shared34. width.tsv conserve pour chaque import le premier
diagnostic, sa cause, le nombre de références et la présence de son objet.
Les dossiers closure contiennent remaining.tsv et abi-priority.tsv. Les
ressources, variantes générées et résultats restent locaux.

| Mesure | Témoin | Lot x64 |
| --- | ---: | ---: |
| Objets de l’overlay sur 3 788 | 3 724 | 3 788 |
| Unités compilées sans adaptation locale du C | 3 668 | 3 460 |
| Fonctions globales hors 31 adaptateurs de sélection | 3 701 | 3 765 |
| Imports bloqués par la compilation de l’overlay | 62 | 0 |
| Imports après résolution transitive | 392 | 298 |
| Appels signalés par le contrôle de signatures | 639 / 12 662 | 529 / 13 211 |

Les 55 imports classés pointer/width se répartissent entre signatures,
adresses, stockage partagé et fonctions de rappel. Par exemple le curseur
occupe un mot avant le compteur. Le choix de cible enregistre une clé EUR
sur 32 bits et la résout en fonction native pour l’appel direct. Les 78
références correspondent à 31 fonctions. Deux ont été exercées par le
test de sélection. Six déclarations absentes et un en-tête SDK manquant
expliquent les sept autres échecs importés. Deux unités supplémentaires
hors de ces imports compilent également. Le partage des données principales apporte 32 résolutions de plus.
La disparition de 96 imports
expose DuelBackground_Run et data_020ce390. Le gestionnaire de chargement
du duel requiert une adresse de carte graphique sur 64 bits.

Les sondes Linux avec UBSan et PE sous Wine testent les deux côtés, les
listes, 30 recherches sur cinq zones, 2 926 cibles locales ou circulaires,
194 560 bits de genre, le seuil de Royal Oppression, 596 textes français
et les limites du descripteur de chargement. Le relevé reste un diagnostic.
Des conversions tronquent encore des adresses, dont Script_Open dans
022b5180. Les écritures matérielles, les données EUR et les services
non liés interdisent de lancer cette archive telle quelle. Le parcours
normal emploie le module principal pour préparer le duel.

### Tables de cartes et préparation des decks

Le lot suivant conserve les corps C du chargement et de la libération
des cartes. Les vues partielles de CardData utilisent un propriétaire
commun. La sonde charge trois fichiers sans langue, puis huit avec la
langue française. Elle vérifie les 3 040 recherches et deux libérations
consécutives. Les chemins du banc sont privés. L’exécutable interactif
n’utilise pas ce lecteur de fichiers de test.

Le lecteur de descriptions utilise la seconde colonne des 1 461 paires
d’offsets EUR. La sonde compare les 3 040 lectures au fichier français,
y compris les octets non modifiés du tampon partagé de 1 024 octets.
Le second propriétaire reçoit l’index de 614 miniatures. Le pointeur
du fichier et l’adresse de sa case restent entiers sur les deux hôtes.
Deux cases, un rechargement et une double libération sont vérifiés.
Le lot passe ainsi de 300 à 298 imports et de 533 à 529 alertes.
Le démarrage graphique 0229a19c conserve des accès directs aux registres.
Seuls les lecteurs sont exécutés dans ce test. Le relevé brut utilise
encore la version DS de Duel_RunScene, tandis que le parcours natif
emploie sa variante typée. Leurs diagnostics ne sont pas interchangeables.

Les 66 étiquettes du stockage de scène et de sauvegarde sont positionnées
d’après les symboles EUR, les fragments BSS et trois tailles de définitions C.
Les deux vues de la table de restrictions sont séparées de deux octets.
Les tests exercés incluent le partage des zones de deck et des quantités
possédées, 256 sorties du générateur et 32 paires de decks aléatoires.
Les stocks de cartes du test sont isolés de la sauvegarde personnelle.

Le chargeur vérifie les 144 références de deck hors entrée vide. Les
entrées 56, 99 et 105 pointent vers deck/011.ydc, absent de la ROM EUR
vérifiée. Aucune substitution. Les 141 autres sont lues, comparées
octet par octet, avec nom français lu à la demande puis en mémoire.

Sur ce relevé avec cache et six tâches, le témoin prend 4,89 s pour
4 596 objets réutilisés et 146 compilations. Le lot prend 5,98 s pour
4 639 réutilisations et 83 compilations. Les graphes diffèrent. Ce test
ne démontre pas une réduction du temps total. Il reste 103 données EUR
sans propriétaire, 66 données en assembleur et 129 autres imports.

Comparaison indépendante du deck adverse, toujours depuis native.

```sh
python3 -B tests/meet_route.py "$ROM" --deck-hash >build/opponent-oracle.log
GX_CHECK_OPPONENT=1 make -s -j2 -f duel_probe.mk fx fx-win
python3 -B tests/compare_opponent.py build/opponent-oracle.log
```

La référence EUR entre dans la scène 52 à 43 409. Les 264 octets du
deck adverse apparaissent à 43 412. Le pas interne passe à 2 à 43 413,
puis à 3 à 43 988. Les sondes vérifient le deck 123 de niveau 3 et
le nom français complété à 26 octets. Le test compare les données
produites séparément. La vérification suivante porte sur le parcours normal.
Le programme de référence est absent du PE et des sondes.

### Entrée du duel depuis la carte

Après la compilation des deux exécutables et les sondes ci-dessus,
utiliser le même préfixe Wine pour les comparaisons.

```sh
GX_CHECK_OPPONENT=1 python3 -B tests/meet_route.py build/replay/native/build/island >build/owner-linux.log
GX_CHECK_OPPONENT=1 python3 -B tests/meet_route.py build/replay/native/build/win64/island.exe >build/owner-wine.log
python3 -B tests/compare_meet.py build/opponent-oracle.log build/owner-{linux,wine}.log
python3 -B tests/compare_opponent.py build/opponent-oracle.log build/owner-{linux,wine}.log
```

Les deux premières commandes se terminent avec le code 11. Chaque
exécutable écrit un fichier privé encounter.bin à côté du programme.
Le comparateur contrôle les cinq images de 43 409 à 43 413 incluses.
Les deux hôtes concordent avec la référence pour le pas, le niveau,
les 264 octets du deck et les 26 octets du nom, y compris la lecture
partielle à 43 412. Une copie des données au retour de la fonction
masquait cette étape. Le stockage commun de la scène, des touches
et de la sauvegarde rend les écritures visibles pendant la suspension.

Le mode 2 demande le module 3. Le mode 1, vérifié isolément, demande
le module 2. Les deux s’arrêtent avant le rappel non lié. Le moteur
d’affichage du pierre-feuille-ciseaux et le duel restent à intégrer.

### Ressources du module 3

```sh
make -s -j2 -f scene_probe.mk janken-check
make -s -f scene_probe.mk janken-inventory
```

Les tests privés Linux avec UBSan et PE sous Wine exécutent les routines
C Ov003_WriteSpritePaths et Ov003_WriteMap. Ils vérifient 24 chemins
dans la ROM, six pointeurs de texte relocalisés et les limites de deux
cartes de texte. Les noms de répertoire de la ROM varient en casse.
La recherche ignore ces différences uniquement sur demande.

Le relevé du module 3 passe de 152 à 105 imports directs puis de 265
à 218 après résolution. Les 47 fournisseurs sont des chaînes nommées
et une table de pointeurs. Ces mesures sont indépendantes de celles
du module 2. Elles ne valident ni le chargement des sprites ni le rendu.

### Reproductibilité de la liaison PE

Après préparation de la cible island, lancer une fois depuis native avec
ZIG exporté et les fichiers de build à jour.

```sh
python3 -B tests/pe_links.py
```

Le pilote emploie les mêmes objets dans le même ordre avec ou sans cache.
Le mode sans cache recompile toutes les unités du pilote. Les archives
de navigation et les objets de carte restent fixes. L’ancien chemin
mixte provoquait un doublon du lecteur de mode de communication puis une
différence de disposition de 26 112 octets. Une seule définition subsiste.
Les deux champs TimeDateStamp de COFF et du répertoire de débogage du PE
non signé sont fixés à zéro lors de la construction. Le test compare les
fichiers complets sans ignorer de champ. Lors du premier contrôle, deux
compilations de 380 objets ont pris 3,56 et 4,61 s puis les deux liaisons
avec réutilisation ont pris 0,31 et 0,32 s. Les quatre PE de 529 408 octets
sont identiques. Ces durées excluent la génération des archives.

### Entrées communes au module 3

La sonde placement-test vérifie en alternance les deux limites de tuiles
OBJ de 32 et 128 octets sur les deux moteurs. Les couleurs, le début du
sprite et la deuxième tuile sont vérifiés sur 512 pixels. Les sept
séquences et les cinq images de préparation de la rencontre restent
identiques aux références sur Linux et Wine.

```sh
make -s -j2 -f scene_probe.mk janken-sync
make -s -f scene_probe.mk janken-inventory
```

Les 218 imports se répartissaient entre 150 zones de données assembleur,
14 routines ARM, 24 échecs de compilation, 14 symboles du runtime,
12 autres modules ou banques, trois données EUR non affectées et un
symbole non indexé. La réutilisation du stockage de scène, des touches
et de la sauvegarde et les primitives de synchronisation réduisent ce
total à 190. Le résolveur ajoute 939 unités en dix passes.

Le verrou réentrant préserve le masque imbriqué des appels participants.
Les barrières sont limitées à la mémoire CPU cohérente. Pas de traitement
des interruptions asynchrones. Les trois routines PacketQueue d’origine
effectuent 512 cycles avec et sans section critique englobante. Le test
ne couvre pas le chemin de rebouclage de Peek qui convertit un pointeur
nul en entier. Les données de contrôle et de duelliste sont vérifiées
sur les deux côtés. Les tests de file n’ouvrent aucune connexion.

### Contrôle isolé de la sortie du pierre-feuille-ciseaux

La cible placement-test lie les modules de contrôle avec les mêmes
fournisseurs que le parcours normal. Relancer init-objects avant de
reconstruire les deux tests de placement. La génération des vues vérifie
le module, le nom et l’adresse EUR des services de la branche précédente.

Le test demande le module 3 à Duel_RunScene. Il charge les banques EUR
des pièces, de leur éclat et de l’horloge, ainsi que les tables de cartes
et de texte. Il appelle Ov003_RunJanken jusqu’à la fin, avec les routines
originales de sélection, de résultat et de transition. Parmi 20 graines
par hôte, les trois résultats sont observés. Les touches et les trois
rectangles tactiles sont testés. Les deux moteurs terminent le volet
de fermeture sur 768 entrées chacun.

Ov003_FinishJanken libère ses ressources et fixe firstPlayer pour les
deux côtés. Scene_SetFunction conserve la clé EUR sur quatre octets
et place le rappel x64 à part. Le test appelle le rappel enregistré
et vérifie la demande du module 2 par le code d’origine. Aucun de ces
tests ne force une progression dans l’exécutable du jeu. Les services
réseau non liés font échouer le test si un chemin en a besoin.
Le chargeur complet, les figures, le dessin par image et la progression
normale de cette scène ne sont pas couverts par cette sonde.

### Comparaison du contrôle et des animations

La sonde appelle désormais Ov003_UpdateJanken, y compris le dessin des
figures et des pièces par les routines originales. L’adaptateur conserve
la banque et l’index de cellule ensemble pendant l’envoi des sprites.
Les ressources sont encore chargées par la sonde. Pour reproduire le
test, lancer ces commandes depuis native après la construction habituelle
des deux placement-test, avec le même préfixe Wine.

```sh
python3 -Bu tests/meet_route.py "$ROM" --deck-hash --janken >build/hand-oracle.log
export GX_JANKEN_TRACE=1
(cd build/replay/native/build && ./placement-test && cd win64 && wine placement-test.exe) >build/hand-native.log
python3 -B tests/compare_janken.py build/hand-oracle.log build/hand-native.log
```

Le 21e essai part du compteur 43558 après chargement, avec l’apparence
EUR observée. Il rejoue les pressions de A espacées de 90 images sur la
même fenêtre que meet_route.py. Les 16 champs comparés correspondent
sur les 546 mises à jour de 43441 à 43986 incluses sous Linux et Wine.
Le test exclut le compteur du gestionnaire de scène externe et les
pixels. Les 582 empreintes des deux écrans restent privées. Le dernier
contrôle de cache produit quatre PE identiques de 529920 octets, en
3,52 et 4,21 secondes à froid puis 0,35 et 0,31 avec réutilisation.

### Parcours normal du pierre-feuille-ciseaux

Le point d’entrée reste `build/replay/native/build/win64/island.exe`,
à lancer depuis son répertoire après la construction décrite plus haut
(y compris `scene_probe.mk init-objects`). La cible Linux est
`build/replay/native/build/island`. Aucun fichier privé à publier.
La demande vérifiée du module 3 passe par le chargeur de banques puis
par Ov003_RunJankenScene. Le rappel posé par Ov003_FinishJanken revient
à Duel_RunScene. La demande suivante s’arrête explicitement à l’entrée
de l’overlay 2, avec le code 11 dans le mode de trace.

Le chargement des graphismes utilise les copies possédées par le tas du
duel. Le transfert BGDT conserve les tuiles réutilisées et respecte le
signe du numéro de palette. Les couches de texte de 512 pixels utilisent
deux blocs de carte. Les 20 graines et la répétition de la référence
en isolation passent désormais par l’initialisation et les étapes
d’origine. Le mode réseau reste indisponible.

```sh
export GX_CHECK_OPPONENT=1
python3 -B tests/meet_route.py build/replay/native/build/island --janken >build/play03-linux.log
python3 -B tests/meet_route.py build/replay/native/build/win64/island.exe --janken >build/play03-wine.log
python3 -B tests/compare_opponent.py build/hand-oracle.log build/play03-{linux,wine}.log
python3 -B tests/compare_janken_route.py build/hand-oracle.log build/play03-{linux,wine}.log
```

Les deux commandes de jeu doivent actuellement rendre 11. Le dernier
comparateur échoue tant qu'un seul état ou une paire d'écrans diffère.
Le relevé contient 580 états et 579 paires identiques entre Linux et
Wine. La dernière demande ne produit aucune image. La comparaison EUR
trouve 553 paires différentes, dès 43409. Le compteur et la graine sont
déjà différents à 43409. L’initialisation finit à 43435, la référence
montre sa première mise à jour à 43441. La lecture courante du clavier
rétablit les confirmations de 43550 et 43730. Les 15 autres champs
concordent de 43550 à 43988 inclus, avec premier joueur 0 à 43987 et
demande du module 2 à 43988. Aucun recalage du compteur ni du tirage.

Le contrôle PE à ce jalon donne 567296 octets et le SHA-256
`491cfb409577a1895acd9cc1df686bfef073201e67b90be4159ee4d50dd959f2`
sur les quatre liaisons. Avec les parcours concurrents, les deux mesures
à froid sont 8,40 et 9,32 s, à chaud 0,55 et 0,60 s.

Pour le duel, `make -sf duel_probe.mk shared-inventory` génère quatre
tables de rappels à partir de 22 relocalisations EUR. Les signatures
des appelants et des fournisseurs sont vérifiées avant génération.
Le relevé passe de 298 à 294 imports manquants. Les tables à argument
entier en 022c8390, 022c841c, 022c84c4 et 022c84d4 restent exclues
à cause des signatures divergentes. Le gestionnaire 0229ad88 et ses
quatre cibles ne sont pas exécutés dans le parcours.

### Initialisation native du module 2

La version actuelle appelle 0229ad88 avec les deux premiers gestionnaires
C de la table EUR. Les indices sont contrôlés après chaque retour. Les
mesures de cette section avant le raccordement de 0229a7e8 sont historiques.
Voir le dernier relevé ci-dessous pour les commandes de vérification actuelles.

Le générateur duel_boot.py adapte les registres du gestionnaire et de son
VBlank, les pointeurs de cartes et d’objets 3D ainsi que le stockage du
lecteur de scripts. Le compilateur élimine les chemins de ce lecteur
encore inaccessibles. La mémoire de textures est initialisée sans
prétendre rendre les modèles. La sonde placement-test vérifie les deux
moteurs et quatre groupes de registres écrits par le VBlank original.

```sh
python3 -Bu tests/meet_route.py "$ROM" --deck-hash --janken --duel --counter >build/boot-oracle.log
export GX_CHECK_OPPONENT=1
python3 -B tests/meet_route.py build/replay/native/build/island --counter --janken >build/play02-linux.log
python3 -B tests/meet_route.py build/replay/native/build/win64/island.exe --counter --janken >build/play02-wine.log
python3 -B tests/duel_boot.py build/boot-oracle.log build/play02-{linux,wine}.log
python3 -B tests/compare_opponent.py build/boot-oracle.log build/play02-{linux,wine}.log
python3 -B tests/compare_janken_route.py build/boot-oracle.log build/play02-{linux,wine}.log
python3 -B duel_reach.py
```

Les deux exécutions se terminent par 11. Les treize champs scalaires
de l’initialisation concordent à index égal, à 44017 contre 44016.
Le contrôle de l’état signale séparément les écarts temporels.
La donnée C initiale de la graine, 1, remplace le zéro implicite. Sur
44017 observations communes, le nombre d’écarts du générateur passe
de 44017 à 783. La référence a déjà avancé le générateur avant l’image
zéro. Le premier écart du compteur arrive à 42. Les 553 différences
sur 579 paires de la rencontre subsistent.

duel_reach.py s’utilise après shared-inventory. Pour chaque entrée le
fichier TSV privé donne le plus court chemin d’objets vers chaque import
manquant. Il inclut les branches non prises et utilise le relevé global,
distinct de la liaison ciblée de l’application.

### Mélange initial, test isolé de la routine 021ae89c

Le gestionnaire d’affichage 0229a7e8 reste bloqué. Le test de son
appelant hors ligne utilise les 556 octets de configuration produits
par le parcours natif. Les deux côtés sont préparés par 0229e5a0.
Les commandes 13 et 20 viennent du répartiteur d’origine après
propagation des constantes. Le calcul des positions passe le résultat
Point par adresse, comme les deux fonctions voisines. Les coordonnées
proviennent du chargeur de tables scalaires EUR déjà vérifié.

Depuis native après la construction habituelle, avec ROM, ZIG et
WINEPREFIX configurés comme ci-dessus, exécuter les commandes suivantes.
La capture des entrées demande un lancement avec la variable de trace
et l’option de test. Les fichiers restent dans build.

```sh
make -sf duel_probe.mk fixture
make -sj2 -f shuffle.mk build/shuffle build/shuffle.exe
python3 -Bu tests/meet_route.py "$ROM" --shuffle --counter --duel --deck-hash --janken >build/shuffle-ref.log
python3 -B tests/meet_route.py build/replay/native/build/island --shuffle >build/shuffle-native.log
python3 -B tests/check_shuffle.py build/shuffle-ref.log
```

La capture native s'arrête avec le code 11 et le dernier test rend 1
tant que la graine ou les cartes divergent. Les résultats Linux avec
UBSan et PE sous Wine sont identiques sur 9692 octets. Le premier
joueur, les 8000 points de chaque côté, les effectifs de 40 et 64
cartes, les deux réserves et les trois commandes initiales concordent.
La référence à 44039 diffère pour l’aléa et l’ordre des deux decks.

Une deuxième exécution isolée utilise le compteur de la référence au
moment où Duel_RunScene initialise la graine. Le test exige que les
556 octets ainsi obtenus correspondent à l’empreinte indépendante
avant tout calcul. Dans ce contrôle, les onze résultats concordent.
Aucun état de référence ne revient dans l’application.

Pour la graine naturelle, le compteur vaut 43616 contre 43557. Le
décalage est nul à 12613, puis atteint 22 à 19091, 23 à 25052, 53 à
41561 et 59 à 43410. Les intervalles de chargement sur la carte
expliquent une part des écarts observés. Ne pas ajouter de délai de scène.
Le dernier relevé signale 527 arêtes suspectes sur 13231 et toujours
294 imports. Les deux constructions PE propres et les deux liaisons
avec cache donnent 571904 octets identiques.

### Données et objets de la seconde étape de l’overlay 2

La cible navigation produit les fichiers privés duel-records.bin et
duel-commands.bin. Les commandes restent en mots de quatre octets.
Les 79 entrées C des deux scripts initiaux et les 78 définitions de
022cd090 utilisent des pointeurs natifs. La table comprend 76 en-têtes
non nuls. Le générateur vérifie l’assembleur de données, la ROM et les
relocalisations. Il conserve les quatre octets d’un opérande traversant
le symbole 020d18f2. Le paquet comporte 2 668 enregistrements et 3 549
références vérifiées. Les deux adresses 02080280 restent opaques.
Les types 1, 2 et 3 sont ouverts sur le chemin vérifié. Les scripts
contenant des éléments de type 6 restent indisponibles.

Les mêmes primitives de transfert de palettes, cartes, tuiles et
matrices servent aux deux moteurs. GraphicsLoad_Map accepte une
destination RAM bornée hors du champ DS de 32 bits. Le code original
fait le décalage de page et la copie centrale du terrain. Le sélecteur
de la bannière reste limité aux états 1 et 2 du mode hors ligne.
Le curseur C++ utilise sa méthode virtuelle. Les gestionnaires de
messages 12 et 26 partagent le propriétaire d’affichage dont les deux
premiers pointeurs décalent les champs suivants de huit octets.

### Rejouer la rencontre et les tests isolés

Depuis native, après les cibles island et placement-test décrites plus haut,
conserver les mêmes variables ROM, ZIG, WINEPREFIX et WINEDEBUG. La
première commande produit une référence indépendante avec la ROM EUR
privée. Le jeu Windows n’utilise aucun émulateur. Réutiliser la capture
si elle contient déjà les lignes queue, banner, shuffle, boot et clock.

```sh
python3 -Bu tests/meet_route.py "$ROM" --queue --shuffle --duel --counter --deck-hash --janken --banner >build/queue-eur.log
export GX_CHECK_OPPONENT=1
python3 -B tests/meet_route.py build/replay/native/build/island --janken --counter --shuffle --reads >build/play02-linux.log
python3 -B tests/meet_route.py build/replay/native/build/win64/island.exe --janken --counter --shuffle --reads >build/play02-wine.log
python3 -B tests/duel_boot.py build/queue-eur.log --board build/play02-{linux,wine}.log
python3 -B tests/compare_opponent.py build/queue-eur.log build/play02-{linux,wine}.log
python3 -B tests/clock_budget.py build/queue-eur.log build/play02-{linux,wine}.log
make -sj2 -f shuffle.mk build/shuffle build/shuffle.exe
python3 -B tests/check_shuffle.py build/queue-eur.log --live
```

Le contrôle strict du mélange rend 1 si l’ordre des cartes diffère.
Vérifier la concordance des deux tampons de 9 692 octets puis le
contrôle isolé à compteur égal. Le fichier matched-counter.bin est
réservé à placement-test. Aucune graine n’est imposée à island.

```sh
(
  export GX_BANNER_TRACE=1 GX_JANKEN_TRACE=1 GX_TEST_QUEUE=1
  cd build/replay/native/build
  ./placement-test && cd win64 && wine placement-test.exe
) >build/obj-check.log
(
  export GX_TEST_QUEUE=1 GX_TEST_MATCHED=1
  cd build/replay/native/build
  cp ../../../matched-counter.bin .
  cp ../../../matched-counter.bin win64/
  ./placement-test && cd win64 && wine placement-test.exe
) >build/queue-matched.log
python3 -B tests/compare_banner.py build/queue-eur.log build/obj-check.log
python3 -B tests/compare_draw.py build/queue-eur.log build/obj-check.log build/queue-matched.log
```

### Résultats et limites du parcours

La réouverture des fichiers libérés réduit l’écart de graine de +59
à +35. Le dernier compteur égal précède l’image 12740. Ensuite la
référence suspend 34 incréments de plus sur la carte et deux de plus
dans la chambre. Le natif en suspend un de plus dans la scène 52.
La première lecture à examiner est BustupBG/b_bg33_a.LZ5bg à 12738.
L’écart du compteur change le tirage du pierre-feuille-ciseaux. Le
premier joueur reste 0. La demande du module 2 passe de 43988 à 44168
dans le parcours natif. Les indices 1 et 2 sont atteints à 44197 et
44216 contre 44016 et 44039. Les treize champs vérifiés concordent aux
deux transitions. L’application s’arrête explicitement avec le code 11
avant 0229a98c.

La sonde isolée utilise les paquets de la rencontre. Elle exécute
les commandes 1 et 85, la mise à jour du mode 26, les transferts de la
main et les ouvertures du script 73. Sur 105 observations EUR de la
bannière, les 16 mots correspondent avant VBlank pour 54, après pour
3 et dans les deux cas pour 48. Pas de référence à la mise à jour 3.
Le compteur de carte et les intervalles de neuf mises à jour entre
les cinq pioches concordent. Les cinq cartes diffèrent avec la graine
naturelle 43592. À compteur égal 43557 les cinq cartes et les 24 champs
de première pioche concordent. Les identifiants des
cinq cartes adverses concordent également à compteur égal. Ils diffèrent
tous avec le compteur naturel.

### Portée des sondes de scripts et de modèles

Le test de pioche exerce le corps original de la boucle Script_UpdateAll
sur les groupes de l’effet 73. Il accumule d’abord les cinq effets pour
tester leur fermeture simultanée et le remplacement de deux demandes de
texture à destination identique. Les cinq rappels d’origine libèrent les
emplacements après neuf passages. La deuxième commande 85 s’exécute alors
avec les effets adverses et leurs rappels. Les mains atteignent 5 et 5,
les paquets passent de 40 à 35 et de 64 à 59. Les pioches adverses arrivent
aux mises à jour 2, 11, 20, 29 et 38 après libération de la première
commande 85. La comparaison porte sur ce temps relatif. Le test ne valide
ni la chronologie globale, ni le transfert des textures en attente, ni le
rendu de ces cartes.

Le lecteur des commandes conserve les deux piles de pointeurs natifs.
Le préfixe commun occupe 144 octets et l’objet caméra 248. Un témoin après
cet objet vérifie que la remise à zéro ne déborde pas. Le premier mot de
l’éclairage à 020e1854 et la suite à 020e1858 sont contigus. La sonde
couvre trois mises à jour de lumière et deux interpolations simultanées.

La cible navigation prépare aussi archive-check.txt à partir de la ROM
locale. La sonde vérifie la taille et le CRC de 918 membres extraits par nom
dans 362 archives NARC plates. Les lecteurs de modèles et d’animations
vérifient ensuite les tables, les pointeurs et la restitution de mémoire
pour 362 YIMD, 261 YICA, 74 YITA et deux variantes YIMA (189 et 32).
Les variantes 9f67 et 9f68 utilisent des enregistrements de 16 et 24 octets.
Les fichiers générés restent privés.

### Commandes de modèles et transferts

Après les deux essais de pioche ci-dessus, relancer le même binaire
avec les groupes initiaux. Les deux fichiers de test restent locaux.

```sh
(
  unset GX_TEST_FIELD
  export GX_TEST_QUEUE=1 GX_TEST_GROUPS=1
  cd build/replay/native/build
  for mode in natural matched; do
    unset GX_TEST_MATCHED
    if test "$mode" = matched; then export GX_TEST_MATCHED=1; fi
    ./placement-test && (cd win64 && wine placement-test.exe) || exit 1
  done
) >build/groups.log 2>&1
grep 'group tick' build/groups.log
```

Le générateur vérifie les octets de 020e1090 à 020e5c60 exclu.
La boucle à 020e1dd0 était absente, puis celle à 020e2e40. Toutes deux
sont atteintes par exécution séquentielle avant le premier saut arrière.
Les deux tables de modèles (10 et 115 entrées) et celle de textures
(17 entrées) ont le même pas de 44 octets. Le lecteur distingue les
opérandes par la destination de leur relocalisation et refuse les index
hors limites, les mauvaises tables et les copies de mots hors du script.

Les commandes 42 et 43 appellent func_02025fe4. Le bloc NARC appartient
au premier chargeur ou est emprunté à un autre objet du groupe.
La relation de parenté pour les textures est indépendante de cet emprunt.
Dans le test sans clé de terrain, trois appels de ScriptPlayer_Update puis Object3d_Update
avec vidage de la file par func_02010b08 donnent 11 modèles, 8 parents
référencés, 7 emprunts, une animation et 9 transferts au premier appel.
La sonde libère ensuite les 77 objets de cartes en ordre inverse et
vérifie la mémoire du groupe zéro après trois mises à jour différées.

Le test des lecteurs vérifie séparément 1 936 transferts et la réutilisation
du cache sur 354 modèles avec texture. Les rappels de dessin de deux
modèles soumettent une liste de 11 676 octets et cinq listes totalisant
20 596 octets au collecteur GX de diagnostic. Celui-ci ne produit aucun
pixel. Le cinquième format d’animation et les commandes non reliées
arrêtent explicitement le traitement. Les essais isolés ne font pas
avancer le parcours normal au-delà de l’entrée de 0229a98c.

Dans tests/clock_budget.py, distinguer le compteur lu à l’image 43 413
(43 557 EUR et 43 592 natif) du premier changement de générateur dans
la scène 52. Ce dernier apparaît à 43 441 en EUR avec 43 558 et à
43 435 en natif avec 43 593. À 43 615 les états deviennent 1 938 044 519
et 1 321 457 775. Le compteur du jeu reste libre.

### État des modèles du terrain de la première rencontre

Les deux parcours --shuffle écrivent aussi duel-field.bin. Le jeu enregistre
la clé du terrain, lue à +0xb84, séparément du paquet. La sonde précédente
ne copiant que les paquets et les options, sa clé était nulle. Son terrain
à 11 modèles reste un test de transfert, sans comparaison EUR.

```sh
python3 -Bu tests/meet_route.py "$ROM" --models >build/models-oracle.log
(
  export GX_TEST_QUEUE=1 GX_TEST_GROUPS=1 GX_TEST_FIELD=1
  cd build/replay/native/build
  for mode in natural matched; do
    unset GX_TEST_MATCHED
    if test "$mode" = matched; then export GX_TEST_MATCHED=1; fi
    ./placement-test && (cd win64 && wine placement-test.exe) || exit 1
  done
) >build/field02.log 2>&1
python3 -B tests/compare_models.py build/models-oracle.log build/field02.log
```

Avec la clé 21 capturée par les deux exécutables, le jeu sélectionne le
terrain 43. La sonde utilise aussi la boucle de publication des huit
compteurs des piles extraite de 022b595c. Sans elle les objets 4 et 8 ont
une échelle verticale nulle. Cette boucle est réservée au test et ne
remplace pas la fonction complète dans le jeu.

Les appels ScriptPlayer_Update, Object3d_Update, ScriptPlayer_Draw et
Object3d_Draw conservent leur ordre. Trois passages isolés donnent
12 modèles dont 9 avec parent, 7 emprunts et 2 animations. Aucune liste
GX au premier passage, puis 54 listes de 36 324 octets au total par
passage. Ce sont des mesures du port. La sonde vérifie les matrices,
la restitution de trois palettes après modification et la libération.
Elle ne vérifie ni le résultat visuel ni la sortie du moteur de duel.

La référence indépendante donne à 44 048 les mêmes 12 mots caméra et
18 valeurs par objet, soit 228 sur 228 avant transfert. À 44 049,
six différences subsistent sur les objets 1, 2 et 4. Les objets 1 et 4
sont toujours en attente côté EUR. L’animation du parent 1 et celle
de l’enfant 2 avancent trop tôt sur l’hôte. La sonde vide les neuf
transferts, tandis que Main_RunLoop limite les transferts selon VCOUNT,
la demande de vidage et la fonction poll. Aucun quota mesuré n’est
imposé au jeu. Le compteur de script EUR passe de 2 à 6 entre deux
observations. Le comparateur strict retourne 1 et signale l’absence
de la troisième observation.

### Dépendances transitives

Après la cible navigation, avec ROM et ZIG définis, lancer les deux
relevés séparément. Ils partagent le répertoire build/shared34.

```sh
make -sf duel_probe.mk shared-inventory
python3 -B duel_reach.py
make -sf duel_probe.mk model-inventory
python3 -B duel_reach.py
```

Le relevé de base identifie 202 imports. Le relevé avec les modèles et
le même code de banques vidéo que le jeu en identifie 186, dont 125
depuis 0229a7e8 et 184 depuis 0229a98c. Les neuf passes ajoutent 807
unités et résolvent 820 références, dépendances découvertes comprises.
Aucun doublon. Restent 67 échecs de compilation, 74 données, 27 imports
hôte, 7 autres modules ou banques, 6 références ARM, 3 sources hors C
et deux symboles non indexés. Les 499 alertes sur 13 197 liaisons
restent à qualifier. La liaison seule ne valide aucune fonction.
Le relevé à chaud a réutilisé 4 595 objets et en a compilé 63 en 5,44 s
avec six tâches. Les sept avertissements du relevé concernent cinq
déclarations de la bibliothèque C, un commentaire et la conversion
du résultat de fxMul en entier 32 bits.

### Répartiteur du moteur après les pioches

```sh
python3 -Bu tests/meet_route.py "$ROM" --core >build/core-eur.log
python3 -B tests/compare_core.py build/core-eur.log build/obj-check.log build/queue-matched.log
```

Dans les deux tests de pioche isolés, chaque passage dans la file est
désormais effectué par 021b0a30. La table EUR 022ca988 commence par
021aeaf8. Cette fonction originale renvoie 1. Le répartiteur l’appelle
lorsque la file se libère, incrémente duelStep et remet stepState à zéro.
La transition observée à 44 289 en EUR concorde sur neuf valeurs, y
compris les tailles des mains et des paquets. Le temps de la sonde isolée
ne correspond pas au temps du parcours. Ce test ne vérifie pas les cartes
individuelles, qui restent contrôlées par compare_draw.py.

Le contrôle continue aux images EUR 44 290 et 44 291. 021b0930 appelle
la vérification des effets 0225702c, puis 021b08a8 sélectionne 02265bd8
dans la table EUR 022ca998. Cette première étape demande la commande 2.
021d1250 attend que la bannière et l’affichage des points de vie soient
libres. Sans 022b394c, les deux variations de 8 000 restent en attente
et le compteur reste à 128. La sonde appelle ce module pendant les mises
à jour de la bannière et de la pioche, puis vérifie les deux totaux,
la file et le passage de turnStep à 1. Les neuf valeurs par image
concordent aux deux compteurs sous Linux et Wine.

Le lot initial de turn_effects.mk relie 253 unités entières, dont les tables
de statistiques, les vérifications de terrain et trois fonctions de
l’affichage et de lecture des entrées. Ce nombre mesure la compilation.
Les cartes particulières et leurs effets conditionnels ne sont pas
couverts par la seule ouverture. hand_width.py partage les signatures
avec le relevé COFF. turn_views.py conserve les adresses des cartes
jusqu’au filtre des déplacements. Les rappels des tables d’activation,
le lien réseau et les sélections non raccordées déclenchent des arrêts
explicites. Le jeu conserve son arrêt avant 0229a98c.

### Demande de sélection pendant la phase de pioche

```sh
python3 -B tests/compare_phase.py build/core-eur.log build/queue-eur.log build/obj-check.log build/queue-matched.log
```

La sonde isolée poursuit dans 02262994, qui place 12 et 40 dans la
file. Ov002_EnterPhase lance la bannière et attend la libération des
deux compteurs. La table des six libellés est vérifiée contre les
pointeurs EUR. 022a5984 fait avancer la bannière et 022b394c les
indicateurs. Ov002_CommandHighlightCard sélectionne la zone demandée.
La boucle se termine sur stepState 5, selectionKind 1, sans fabriquer
de confirmation. Le plafond de 89 passages sert à détecter un blocage.

Le comparateur strict retourne 1. De 44 292 à 44 338, les quatre
sondes donnent les mêmes traces. Les neuf champs moteur divergent sur
une image (44 337, état EUR 2 et natif 4). La file diffère à 44 293
(sous-état EUR 0 et natif 1). La bannière diffère sur cinq images dès
44 293. Les observations EUR peuvent tomber pendant une mise à jour.
Cette hypothèse reste à vérifier. Aucun décalage ni saut d’image
n’est appliqué pour compenser. La demande de sélection arrive au même
rang relatif. Les images rendues et le traitement de la sélection
restent à vérifier.

### Sélection du paquet

La sonde poursuit la demande jusqu'à la sélection du paquet. Elle
exécute 021b1254, la commande écran 3, les gestionnaires du plateau et
de la sélection, puis le moteur, dans l'ordre de 0229a98c pour la
lecture des entrées. Le masque tenu passe par pc_keys_update. Le front
de relâchement de A termine le choix. Dans tests/duel_init.inc,
GX_TEST_DELAY_KEY décale cet appui de sept mises à jour uniquement
dans la sonde. Depuis native, après les deux tests de pioche habituels
et avec le même environnement Wine et la même ROM privée, lancer

```sh
python3 -Bu tests/meet_route.py "$ROM" --selection >build/select-eur.log
(export GX_TEST_QUEUE=1 GX_TEST_DELAY_KEY=1
 cd build/replay/native/build
 ./placement-test && (cd win64 && wine placement-test.exe)) >build/choice-delay.log
python3 -B tests/compare_selection.py build/select-eur.log build/obj-check.log build/queue-matched.log build/choice-delay.log
```

Les 25 champs concordent de 44 340 à 44 361 inclus pour les deux
compteurs sur les deux hôtes. La variante se termine à la mise à jour
29 au lieu de 22. Le test vérifie la réponse à l'entrée, sans référence
externe pour la variante. La sélection atteint l'état 6 avant la pioche
supplémentaire. Ce contrôle porte sur l'état, sans comparaison de pixels.

L'ancien champ f_d10 de type pointeur déplaçait idle et selectionDone
de quatre octets sur x64 et écrasait duelStep et actionRunning.
Les deux appelants passent désormais par Ov002Duel. Le pont temporaire
est confiné à pc/legacy_duel.c. Les branches distantes, pages de texte
actives, autres modes de sélection et rappels d'effets non raccordés
échouent explicitement dans la sonde. Les 391 clés, 27 offres et
1 706 entrées d'effets sont vérifiées contre les données EUR avant
la compilation mixte. Ce décompte ne mesure pas les effets exécutés.

### Sixième carte en essai isolé

Relancer placement-test avec GX_TEST_QUEUE=1 et GX_TEST_SIXTH=1
sur les deux hôtes. Conserver les deux sorties dans un journal par
variante (naturelle, compteur témoin, confirmation retardée comme
pour la sélection). Depuis native, exécuter

```sh
python3 -B tests/compare_sixth.py build/queue-eur.log build/sixth-{natural,control,delayed}.log
```

À 44 362–44 364, le moteur passe à six cartes en main et 34 dans le
paquet. Le contrôle à compteur égal retrouve 72 valeurs sur 72. Le
parcours à graine naturelle dans cette sonde en retrouve 63. Les
champs 15 à 17 diffèrent à chaque relevé, dont la dernière carte
4012 au lieu de 4031. Le comparateur renvoie donc 1. Retarder A de
sept mises à jour conserve la carte naturelle. Ajouter GX_TEST_REACTION=1
poursuit les deux réactions jusqu’à la fin de la pioche. Le jeu principal
reste arrêté avant 0229a98c.

Avec GX_TEST_REACTION_SCAN=1 en plus de GX_TEST_SIXTH=1 et
GX_TEST_QUEUE=1, le test s'arrête dès réception de la sixième carte
et interroge 02245dd4 sur les deux joueurs, sans puis avec filtre
dans cet ordre.
Ce test est terminal, car la recherche peut changer le message courant.
L'événement 25 est demandé avant le transfert effectif de la carte.
Sur Linux et Wine au troisième relevé, la valeur associée est 22 en
naturel, 18 à compteur égal et 22 avec A retardé. Les quatre réponses
sont nulles à chaque essai. Ces relevés ne sont pas une référence EUR.

### Réactions de la phase de pioche

Utiliser GX_TEST_QUEUE=1 GX_TEST_SIXTH=1 GX_TEST_REACTION=1 sans
GX_TEST_REACTION_SCAN. Réunir dans chaque journal les sorties Linux
puis Wine. Ajouter GX_TEST_MATCHED=1 pour le témoin seul ou
GX_TEST_DELAY_KEY=1 pour la confirmation retardée seule. Lancer

```sh
python3 -B tests/compare_reactions.py build/{core-eur,queue-eur,response-natural,response-matched,response-delayed}.log
```

De 44 362 à 44 384, les trois variantes retrouvent 207/207 valeurs
du cœur. Le journal EUR core ne publie que les changements. Les
552 valeurs de la file concordent au compteur témoin, 483 en naturel
(écarts sur les champs 15 à 17, statut de sortie 1). Les colonnes
supplémentaires de response contrôlent localement le passage par les
événements 25 et 1, la priorité des deux joueurs et turnStep 2.
Elles n’ont pas d’oracle indépendant. Sans GX_TEST_STANDBY, arrêt à
02267fd4. L'application reste à l'entrée de 0229a98c.

### Préparation et entrée en phase principale

Ajouter GX_TEST_STANDBY=1 aux trois variantes des réactions, sans
GX_TEST_STANDBY_SCAN. Les mêmes entrées alimentent le répartiteur
du tour. La commande 13 est produite par 02267fd4. Le contrôle
terminal indépendant du balayage reste disponible séparément.

```sh
python3 -B tests/compare_standby.py build/{core-eur,queue-eur,standby-natural,standby-matched,standby-delayed}.log
```

Les 55 mises à jour après la pioche donnent les mêmes états dans les
trois variantes sur les deux hôtes. De 44 385 à 44 439, le cœur
concorde 54 fois sur 55, les trois champs de commande 54 fois et
le bandeau 50 fois. Premier écart à 44 386 sur le bandeau et la
commande. À 44 427, la référence rapporte encore l'état 1, la sonde
est à 2. Les deux atteignent le début de la phase principale à 44 439.
Le test strict signale les écarts et renvoie 1. La comparaison ne
porte pas sur les pixels.
