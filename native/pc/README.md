# Modules PC en C et C++

Pour lancer le solo, suivre le [guide de démarrage](../README.md).
L’option `--play` utilise le paquet GXS6 et le démarrage complet. Les modes
de test plus bas restent disponibles pour reproduire des mesures isolées.

## Exécutable Windows reproductible

Dans native, avec Zig dans ZIG et les mêmes options et versions d’outils
sur les deux machines, exécuter les commandes suivantes.

```sh
export WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar"
export SOURCE_DATE_EPOCH="$(git log -1 --format=%ct)"
make -j3 -f pc/release.mk release-windows
sha256sum build/direct/win64/gx-duel-release.exe
```

La commande relie les objets du jeu avec -s et conserve le PE de
diagnostic habituel. Le lancement et les ressources sont identiques.
Pour comparer deux répertoires, utiliser exactement la même valeur
de SOURCE_DATE_EPOCH. Au commit c9e0610a2, les liaisons du clone
propre et les deux liaisons locales avec la date de cette révision
ont donné le même fichier. Les PE de diagnostic différaient dans
les dates et la signature CodeView. Les ressources restent privées.


## Entrée depuis le titre EUR

Depuis native avec ROM absolu et les données privées préparées dans build,
créer un nouveau dossier pour chaque essai.

```sh
make -j3 -f tests/title.mk title-run duel-windows
python3 -B tests/title_reference.py "$ROM" build/ref-portrait portrait
cd build
python3 -B ../tests/compare_title.py "$ROM" portrait pc-portrait ref-portrait
GX_TEST_BACKUP_NEW=pc-portrait/window.bin wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin --title
```

L’option `--title` commence directement à la scène 2. Le fichier
de sauvegarde doit être neuf. Le profil français utilise le nom par
défaut du jeu dans la fenêtre et le nom du firmware de test dans le
comparateur. Le flux PCM avance même en mode silencieux. Z valide.
Le scénario passe par la création du personnage et revient à la carte.
Pour vérifier le clavier, remplacer portrait par character dans les
deux commandes Python et choisir deux dossiers neufs. Le comparateur
contrôle aussi le tick de retour, le nom et l'apparence par rapport
à la sauvegarde indépendante. Le script de test emploie le nom du
firmware de référence. Les touches de la fenêtre restent libres.

Depuis native/build avec ROM absolu et les ressources privées préparées,
ces commandes utilisent des chemins neufs. La dernière lance la fenêtre
avec Continuer disponible. Toute écriture va vers la nouvelle copie.

```sh
python3 -B ../tests/opening_campaign.py "$ROM" essai --home
python3 -B ../tests/opening_campaign.py "$ROM" reprise essai/host.bin
GX_TEST_BACKUP_NEW=partie.bin wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin --title-test=essai/host.bin
```

Sans option le test s'arrête au premier tour du joueur. Avec --home,
il rejoue 75 000 entrées sur chaque cible. Le compteur initial du titre
diffère de celui de la DS. L'adversaire 69 est à (328,88) sur PC au lieu
de (360,232). Les touches divergent donc à partir de 42 530, sans ajuster
la graine. Le fichier title-return.txt contient les pressions après
44 000, en ticks absolus. Le joueur termine ses tours et défausse.
L'adversaire gagne au tour 12. La carte revient à 58 555 et le dortoir
à 59 226 via le menu. Le test vérifie les deux blocs écrits au lit,
compare les 6 924 octets entre cibles en signalant les écarts du profil
invité local, puis recharge chaque fichier sur les deux cibles et sort
du dortoir. Cette comparaison utilise les entrées de la boucle C sans
fenêtre. La comparaison indépendante EUR depuis West reste séparée.

Pour reprendre cette sauvegarde et affronter le duelliste 70, lancer
depuis native avec les mêmes variables. Le dernier test commande
uniquement la fenêtre qu'il a créée. Les fichiers de destination
doivent être neufs.

```sh
make -j3 -f pc.mk build/direct/win64/window-keys.exe build/direct/win64/gx-duel.exe
cd build
python3 -B ../tests/resume_encounter.py "$ROM" rencontre essai/host.bin
GX_TEST_BACKUP_NEW=rencontre/window.bin GX_TEST_CONTINUE=1 GX_MAP_KEYS=rencontre/keys.txt GX_WINDOW_TRACE=1 wine direct/win64/window-keys.exe 'direct\win64\gx-duel.exe' "Z:$ROM" duel-records.bin pc-scripts.bin --title-test=essai/host.bin >rencontre/window.log
python3 -B ../tests/compare_encounter.py rencontre rencontre/window.log rencontre/window.bin
```

Le test suit 7 228 entrées, dont sept avant le premier tick du titre.
Le plateau reçoit 5 000 mises à jour. La trace d'initialisation inclut
la lecture du clavier sans présenter une image supplémentaire. Le
comparateur vérifie les touches, les tours, les phases, les PV et les
emplacements centraux aux mêmes instants que la boucle sans fenêtre.
La carte 4390 attaque la 4106. La cible quitte le terrain et le joueur
atteint la deuxième phase principale. La référence de ce test est la
boucle native sous Linux. Il reste à comparer ce duel à la DS.

Pour la branche Dormir, depuis native, après le parcours --home.

```sh
make -j3 -f tests/title.mk day-test title-run
make -j3 -f tests/title.mk day-test title-run academy-test ROM="$ROM"
python3 -B ../tests/next_day.py "$ROM" lendemain essai/host.bin
```

Le contrôle statique compare le nom et le nombre d'arguments des
48 commandes distinctes utilisées dans les 1 137 fichiers BSC avec
la table de l'overlay 0 EUR. Il ne valide pas toutes les scènes.
Le test C vérifie trois journées, les livraisons, les groupes de dix
raretés et les appels de la machine de script. La reprise du soir
passe du jour 1 au jour 2 au tick 787 puis au chapitre 3/2 sur la carte.
Le test entre à l'Académie au tick 4 976. La touche B ramène le joueur
sur la carte au tick 5 180. Les 5 500 entrées et les traces concordent
sous Linux et Wine. Le test isolé academy-test contrôle les tables de
tutoriels et d'énigmes, les récompenses déjà annoncées et les chemins
de la boutique. Il charge également les noms et descriptions des
26 boosters dans les cinq langues européennes, énumère 1 391 cartes
et vérifie la commande, l’annulation, le total de 450 DP et le tirage
de trois boosters sur deux lignes. Il utilise un inventaire de test en
mémoire et contrôle les exemplaires 32 et 33 ainsi que la dernière
carte de chaque booster.

### Acheter, annuler et recharger

Pour la boutique et l'éditeur, utiliser **GXS4** comme troisième fichier du jeu
à la place de pc-scripts.bin. Les fichiers GXS2 antérieurs restent
lisibles et s'arrêtent explicitement avant la boutique. Dans la fenêtre
Windows, Z sélectionne une copie, S paie (X de la DS), Z ouvre le
booster et X revient en arrière (B de la DS).

Pour le test, depuis native, ROM est un chemin absolu et essai/host.bin
la sauvegarde de fin du premier duel, obtenue avec --home. Préparer
un répertoire neuf en gardant les anciens fichiers intacts.

```sh
make -j3 -f tests/title.mk title-run duel-windows
mkdir build/achat
python3 -B script_pack.py "$ROM" --cards build/achat/pc-scripts.bin
cd build/achat
ln -s ../direct ../duel-records.bin ../sfx.bin .
python3 -B ../../tests/shop_campaign.py "$ROM" parcours ../essai/host.bin
```

Les 10 500 entrées passent par l'Académie puis la boutique à 5 752.
Le paiement débite 150 DP, l'ouverture ajoute cinq cartes distinctes,
le stock passe de 50 à 49 et la seconde visite revient au dortoir
à 9 006 via la carte. Les deux blocs de la génération suivante sont
identiques et les deux rechargements croisés retrouvent 363 DP et la
même collection. Le parcours d'annulation de 7 450 entrées conserve
la sauvegarde initiale. Le test active GX_TEST_INVENTORY dans title-run
pour lire les compteurs sans modifier le joueur.
La comparaison avec la DS du lendemain et de la boutique reste à faire.

Le comparateur accepte aussi title et skip. Les deux exécutables lisent
les mêmes entrées de compare.py. L'entrée en scène est à -7, la première
image comparée à 0. Aucun décalage correctif. Sur portrait, les deux
cibles concordent entre elles. Sur 1 530 images, 674 en haut et 1 431
en bas correspondent à la DS. Premier écart de pixels dès 0, de phase
à -6 et de compteur du script à 231 (DS 0, PC 4). Le compteur concorde
sur 1 440 des 1 537 relevés. La comparaison signale les écarts DS sans
exiger la parité, et échoue en cas de divergence Linux/Wine.

## Couleurs et largeurs du titre

Depuis native avec WINCC et WINAR définis comme ci-dessous, lancer
`make -j2 -f tests/title.mk title-test`. Les deux cibles lient les
objets de libgxpc.a. Sept fichiers proviennent directement de
src/overlay018. Le huitième, pc/title/Ov018_Rgb555ToHsv.c, remplace
trois décalages signés potentiellement négatifs par des multiplications
par 256. Les huit unités emploient l’en-tête du projet via -iquote
pour éviter l’ancien en-tête dépendant de build/shared.h.

Le test balaie les 32 768 couleurs par groupes de 32, compare les
fondus en place et hors place pour six intensités et vérifie les
largeurs des deux choix dans les six langues. L’empreinte 897f192a
provient d’une compilation de contrôle des huit unités originales.
Le test Linux avec détection des opérations indéfinies en mode trap
passe également.
L’unité complète pc/title/ov018_title.c compile sur les deux cibles
avec les registres hôtes, les banques de sprites communes et les champs
pointeurs natifs. Les 23 diagnostics GCC initiaux ont disparu.
La table de phases, Ov018_RunTitleScene et gOv018_BgFiles sont compilés
directement depuis les unités originales. Le test de ressources lit
les quatre fichiers de chacun des dix ensembles de sprites européens.
La sortie utilise Save_DeleteAll sur la sauvegarde de test exclusive.

Le test test-resources ouvre également les banques NCER françaises
du menu et la banque européenne du tourbillon. Le lecteur commun
pc_cell_parts valide les offsets et les longueurs avant de prêter
une vue sur les éléments de sprite. Les quatre cellules du menu
totalisent 13 éléments. Les 44 cellules du tourbillon en ont 1 537.
La limite de 32 éléments reste locale au dessin des animations de
la carte et des scripts. Le test vérifie les lectures tronquées et
la libération des deux banques.
La conversion non affine pc_cell_oams est commune aux scripts et au
test du titre. Elle conserve l'ordre des éléments du fichier, arrondit
les coordonnées au pixel et préserve le quatrième mot de chaque entrée
OAM pour la matrice. Le test vérifie les capacités 0, 32 et 128 sur
les deux banques, avec des décalages fractionnaires positifs et négatifs.

## Contrôles isolés de la carte et du script EUR

Depuis native, après préparation des ressources et des captures indiquée
ci-dessous, utiliser le dossier contenant before-command.bin et story.txt.
Ces tests nécessitent la ROM EUR privée et Wine sur Fedora.

```sh
export WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar"
make -j3 -f tests/story.mk STORY_REF=build/eur-pixels story-test
python3 -B tests/story_audit.py
```

Le test C entre dans Ov000_UpdateStory après WaitText, à partir de
l’état du script à 43371. Il compare 17 mises à jour jusqu’au retour
du script, dont la position et le temps de déplacement du portrait.
Des contrôles distincts couvrent la police LC12, les fondus et la
recherche de chemin dans cinq grilles. Le parcours GXM1 ci-dessous
exécute ce même script depuis la rencontre sur la carte.
Les branches absentes du répartiteur de commandes arrêtent le programme.

Le test de carte lance Ov011_InitMap. Le lecteur C ouvre directement
les tables de l’overlay 11 dans la ROM. Les 13 lieux, les 41 choix de
fond, les six cartes tactiles et les coordonnées des 20 trajets entre
zones sont comparés à une lecture indépendante. Le déplacement du joueur,
le défilement et le coût horaire sont exercés sur ces trajets et dans les
cinq zones. Les durées mesurées sont comparées entre Linux et Wine.
Elles n’ont pas été synchronisées à une capture de déplacement sur DS.
Le test du radar observe la demande de changement de hauteur du son,
sans sortie audio.

Le test de scène appelle Ov011_RunMapScene depuis l’étape zéro avec une
sauvegarde de test au chapitre 1. Deux pressions sur A ouvrent le Centre.
A, Bas, Bas, A sélectionnent le dortoir. Le test compose les deux écrans
pendant les mises à jour et vérifie la demande de chambre, la libération
du chercheur de chemin et le bilan des allocations du groupe 0.
Linux et Wine sortent au tick 278. Ce test finit avant la chambre.
La comparaison visuelle de la carte avec la DS reste à faire.

Le chargement de la fenêtre, sa montée, les textes avec ou sans nom et
les menus sur BG0 et BG3 sont testés séparément. Les tests des noms
utilisent les cinq langues européennes. Les horaires de présence proviennent
des 30 720 octets du tableau de la ROM EUR. Le test de placement exerce
huit phases, les deux types de journée et seize créneaux horaires, avec
des graines de test. Il vérifie que les personnages placés sont éligibles
et que les deux exécutables donnent les mêmes résultats. L’ordre exact
du tirage en partie reste à comparer à la DS. Les messages spéciaux
restent en mémoire et ne sont pas enregistrés dans un fichier.

L’audit compile les unités des overlays 0 et 11 séparément et écrit
les diagnostics dans build/story-audit. Les fichiers .objects et .tsv
distinguent les objets accessibles et les références sans fournisseur.
Ces objets d’audit ne sont jamais liés au jeu. Seules les unités
sélectionnées dans pc/frame_units.mk entrent dans cette partie du port.

## Duel interactif Windows

Le programme gx-duel.exe ouvre le premier duel depuis une capture privée
prise avant ou après le pierre-feuille-ciseaux. Il affiche les deux
écrans 256 × 192 à l’échelle 2. Seul un segment de la campagne est
accessible, sans son, avec sauvegarde de test facultative. La comparaison avec la DS reste
en cours. Les gestionnaires d’effets absents provoquent un arrêt explicite.

Depuis native sur Fedora avec ZIG défini en chemin absolu,

```sh
make -j3 -f pc.mk WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar" duel-windows
export ROM="$(realpath ../../../orig/baserom_eur.nds)"
python3 -B tests/prepare_duel.py "$ROM"
python3 -B tests/pack_handoff.py build/replay/native/build/duel-start.bin build/play02-linux.log build/host.gxh
cd build
wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin host.gxh
```

Pour jouer le pierre-feuille-ciseaux, passer à la place de host.gxh
le fichier privé local-request.bin (GXJ1, 452 octets). Ce dernier contient
la demande locale de scène 52, le compteur courant et un extrait de
sauvegarde incluant le nom et le deck du joueur. Le jeu lit le deck adverse
dans la ROM et décide de l'ordre des joueurs. Les autres modes de duel
restent hors du périmètre de GXJ1.


Le départ GXM1 (map.bin) précède l’ouverture de la carte en zone Ouest.
Il contient le début de la sauvegarde EUR, les compteurs et l’état des
générateurs aléatoires. Le lecteur ignore l’adresse de l’ancien script.
Il ne reçoit aucune image, aucun trajet et aucun résultat de combat.
Seule la sortie vers le duel local est prise en charge. Les autres
sorties arrêtent explicitement la fenêtre. Lancer les commandes suivantes
depuis native avec les fichiers privés préparés comme ci-dessous.
Le dossier de capture doit être neuf. L’oracle est réservé aux tests.

```sh
python3 -B tests/map_reference.py "$ROM" build/map-ref
(cd build && wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin map-ref/map.bin)
python3 -B tests/compare_map.py build/map-ref
export RESOURCE_DIR=build SHUFFLE_SETUP=build/map-ref/map.bin
export GX_TEST_JANKEN=1 GX_MAP_KEYS=map-ref/keys.txt
export GX_EXPECT_STACK=eur-pixels/scene-stack.bin GX_EXPECT_REQUEST=eur-pixels/eur-entry.bin
GX_MAP_TRACE=h.txt GX_MAP_SCREENS=h.raw make -f pc.mk test-entry
GX_MAP_TRACE=w.txt GX_MAP_SCREENS=w.raw make -f pc.mk test-entry-windows
python3 -B tests/compare_map.py build/map-ref build/h build/w
GX_CONTINUE_KEYS=../tests/map-dice.txt make -f pc.mk test-entry
GX_CONTINUE_KEYS=../tests/map-dice.txt make -f pc.mk test-entry-windows
make -f pc.mk test-window-keys
GX_WINDOW_TRACE=1 GX_CONTINUE_KEYS=../tests/map-dice.txt make -f pc.mk test-window-keys >build/window.log 2>&1
python3 -B tests/compare_window.py build/dice-ref build/window.log
unset GX_MAP_KEYS GX_EXPECT_STACK GX_EXPECT_REQUEST GX_TEST_JANKEN SHUFFLE_SETUP
```

Le comparateur garde le premier affichage DS pour chaque compteur logique.
Les pauses pendant les chargements sont visibles dans map.txt. Aucun
recalage sur les pixels du port. Le test clavier envoie les touches à la
fenêtre depuis un processus séparé. Il vérifie l’invocation, le tour de
l’adversaire, l’attaque puis la reprise après destruction de la carte.

Le fichier map-dice.txt prolonge ce test par les touches du joueur après
la première attaque. Les colonnes donnent le numéro de mise à jour du
duel et le masque des touches. Le dernier zéro indique la fin de la
mesure. Le test vérifie le lancer demandé par la carte 4815, la réponse
5 du moteur, les points de vie 8 000 / 7 200 et la reprise de la sélection.
Le lancer vient du moteur de jeu. Les tests isolés de 4815 et 4816
fournissent séparément les réponses 1 et 6 pour les deux camps.
Le mode GX_WINDOW_TRACE ajoute une ligne de diagnostic par mise à jour
aux lancements avec limite d’images. Le programme externe envoie les
42 pressions à la fenêtre du processus enfant. Pour le parcours prolongé,
un événement Win32 hérité confirme que le pilote a fini d’envoyer les
messages clavier avant le prochain relevé. Sans cet acquittement,
deux touches étaient restées enfoncées une image de trop sous Wine.
Ce signal ne transporte aucune touche et reste inactif en jeu interactif.
Le comparateur utilise
le dossier produit par tests/dice_reference.py (ici build/dice-ref).
Il contrôle les touches réellement reçues et douze champs de jeu dont
les PV et les demandes de dé. L’horloge système et les pixels restent
mesurés séparément par tests/compare_dice.py.

Le départ plus tardif utilise map-exit.bin
(GXS1, 544 octets). Il contient le dernier état avant la sortie de carte,
dont l’événement, la pile des scènes et les données privées du joueur.
Il ne fournit ni le deck adverse ni le premier joueur. Le programme
exécute la sortie de carte, le choix du deck et la demande de duel.
Pour ce parcours, utiliser map-exit.bin à la place de local-request.bin
et définir GX_EXPECT_STACK=eur-pixels/scene-stack.bin pour les tests C
ci-dessous. La fenêtre utilise seulement map-exit.bin et les ressources
normales. Les tests vérifient également la pile après la transition,
puis la dépilent séparément après libération du plateau. La carte ne se
relance pas encore après le duel.
Les commandes suivantes se lancent depuis native avec les ressources
préparées. La première commande utilise l'oracle EUR indépendant de test
pour produire la capture privée et les références. On peut la sauter si
le répertoire existe déjà. L'exécutable Windows ne charge aucune image
ni aucun historique d'entrées de l'oracle.

```sh
python3 -B tests/duel_pixels.py "$ROM" build/eur-pixels
export WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar"
export RESOURCE_DIR=build SHUFFLE_SETUP=build/eur-pixels/local-request.bin
export GX_TEST_JANKEN=1 GX_EXPECT_REQUEST=eur-pixels/eur-entry.bin
GX_JANKEN_SCREENS=host.raw make -f pc.mk test-entry >build/j-host.log 2>&1
GX_JANKEN_SCREENS=win.raw make -f pc.mk test-entry-windows >build/j-win.log 2>&1
cat build/j-host.log build/j-win.log >build/j-both.log
python3 -B tests/compare_janken.py build/boot-oracle.log build/j-both.log build/eur-pixels build/host.raw build/win.raw
make -f pc.mk test-window-keys
unset GX_TEST_JANKEN GX_EXPECT_REQUEST SHUFFLE_SETUP
```

Le journal indépendant boot-oracle.log sert à comparer 16 champs par
mise à jour. La comparaison d'images porte sur les 546 mises à jour
43441 à 43986 incluses, hors chargement et plateau. Le test de la fenêtre
utilise les messages clavier Win32. Le test C contrôle également les
556 octets du passage au plateau et les deux cimetières après le combat.

Le compilateur lit les unités C versionnées. Python prépare uniquement les
ressources privées. Le fichier host.gxh (592 octets) réunit la capture
native de 560 octets et les métadonnées de la trace de la même partie.
Ces fichiers privés préexistants ne sont pas fournis par le dépôt.
L’ancienne capture seule laisse les portraits incomplets. Sur Windows,
placer le PE, sfx.bin, duel-records.bin, pc-scripts.bin
et la capture dans un dossier
privé puis lancer depuis ce dossier dans PowerShell

```powershell
.\gx-duel.exe "D:\jeux\baserom_eur.nds" duel-records.bin pc-scripts.bin host.gxh
```

Les flèches déplacent le curseur. Z valide et X revient ou ouvre les
phases. Entrée et Retour arrière correspondent à Start et Select.
W et Q actionnent R et L. S et A actionnent X et Y. Le clic gauche
sur l’écran inférieur commande le stylet. Échap quitte sans enregistrer.

La cible test-window-keys ouvre son propre processus sous Wine et lui
envoie quinze appuis clavier. À 3812551a8, l’attaque est observée à
l’image 3 100 et le choix revient à 3 400. Le jeu ne reçoit aucun ordre
interne du test. La limite optionnelle en cinquième argument ferme la
fenêtre après le nombre d’images demandé et active la trace de diagnostic.

## Compilation et tests des modules

Depuis native, GNU Make et un compilateur C11 et C++17 suffisent pour la cible
hôte. Les deux commandes suivantes n’utilisent ni Python, ni ROM, ni
fichiers C intermédiaires. La seconde requiert MinGW-w64 et Wine.

```sh
make -f pc.mk test
make -f pc.mk test-windows
```

Avec Zig, définir ZIG avec le chemin du compilateur puis lancer

```sh
make -f pc.mk WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar" test-windows
```

La cible windows construit sans lancer Wine. Les résultats sont
build/direct/{host,win64}/libgxpc.a et pc-check ou pc-check.exe.
OUT permet de repartir dans un répertoire vide. Le PE de test exerce
les transitions des touches, la répétition et le choix d'une carte par
les deux joueurs, avec les lecteurs et l'initialisation de sélection
d'origine. Il ne contient pas le jeu complet. L'archive peut contenir
des références externes vers les autres modules du jeu. Les tests de
parcours mixte sont décrits dans [COMPARAISON.md](../COMPARAISON.md).

Les listes de modules de pc.mk déclenchent la reconstruction des archives.
Les fichiers sources et leurs dépendances .d déclenchent la compilation.
Les directives vpath restent dans pc.mk et pc/frame_units.mk, qui peuvent
modifier la sélection des sources. Utiliser un OUT distinct pour changer
de compilateur ou d’options. GNU ar et Zig ar acceptent le mode rcsD.

Essai isolé sur debce9dd2 avec le nouveau Makefile, trois tâches en parallèle.
Simuler la modification de pc/links_units.mk avec make -W sur les deux
archives passe de 7 414 compilations prévues à zéro, en 3,75 s pour
réassembler les deux archives. Retirer Ov002_ResolveAcidTrapHole.c dans
le clone fait passer chacune de 3 712 à 3 711 membres, même avec un ancien
fichier .tmp. Le rétablir et le recompiler demande deux compilations en
3,60 s et restitue les deux archives octet pour octet. Un changement
d’adapter.h prévoit 504 compilations, contre deux pour registry.inc.
Ces durées ne comprennent ni la liaison des exécutables ni les tests.

## Frontière de migration

Les sources de ce répertoire sont maintenues directement. Les unités
C originales compatibles sont compilées depuis src/overlay002 sans
copie. Le type Ov002Duel du projet reste commun aux deux. La déclaration
alternative Ov002D016c décale les champs après linkEnded sur x64.
legacy_duel.c fait le lien avec les anciennes zones
partagées et les noms des points d'entrée remplacés. Il reste lié à la
sonde mixte et ne fait pas partie de la bibliothèque indépendante.

## Inventaire du parcours mixte à retirer

Sur le jalon 6f1936985, 86 des 113 scripts Python suivis à la racine
de native utilisent replace, re.sub ou once. Cette recherche inclut des
outils sans génération de C. Elle ne mesure pas le nombre de modules
restants. Les principales transformations sont regroupées ci-dessous.

| Domaine | Fichiers représentatifs | Travail restant |
|---|---|---|
| Assemblage du jeu | hybrid.py, host_scene.py, replay_island.mk | Compiler les unités entières depuis une liste explicite. Supprimer la copie du prototype et les substitutions par variante. |
| Moteur de duel | duel_boot.py, turn_views.py, draw_selection.py, queue_abi.py | Remplacer les vues partielles par les fonctions complètes et déclarations partagées. Garder les erreurs explicites dans la sonde. |
| Structures et rappels | duel_width.py, hand_width.py, duel_fits.py, duel_selection.py, screen_abi.py | Séparer les mots sérialisés des pointeurs hôtes et typer chaque famille de rappels. |
| Fichiers et affichage | duel_hud.py, duel_graphics.py, duel_field.py, affine_abi.py | Maintenir les chargeurs en C et centraliser les accès aux registres et transferts. |
| Scripts et 3D | object_native.py, object_command.py | Le cycle de vie et les répartiteurs sont en C dans pc/script_*.c. Raccorder les tables de rappels, les pools et les commandes GX restantes. |
| Édition de liens | probe_dce.py, shuffle_units.mk | Remplacer la spécialisation LLVM des branches partielles par une liaison ordinaire des fournisseurs réels. |

Les contrôles des ressources, la lecture de métadonnées EUR et les
comparaisons de traces peuvent rester des outils externes. Les tables
de données ne doivent pas produire des corps de fonctions métier.

draw_phase.c et discard.c contiennent les fonctions complètes de
pioche et de défausse, également compilées directement par la sonde
mixte. Le test autonome exerce la décision de l'étape 5. La sonde
parcourt les étapes 0 à 9 de l'ouverture. Les branches conditionnelles
de défausse et les effets de cartes restent à vérifier.

duel_queries.c et outcome.c remplacent les quatre transformations
de 021b025c, 021b0388, Ov002_SlotHasEffect et 021b4054 dans turn_views.py.
Les compteurs et les deux lecteurs de chaînes utilisent directement
Ov002Player et Ov002Node. Les tests lient les fonctions originales
Card_HasSameName et 021b3c10. Ils contrôlent les deux mains, les cinq
zones de monstres, les effets ignorés, la valeur 65535 et l'absence de
résultat. La sonde mixte appelle 021b04c8 avant le tour. Les différentes
fins de duel restent à tester en jeu.

reaction.c maintient la file de 32 événements, le changement de joueur
et la mise en forme des mots du paquet. legacy_duel.c contrôle les
positions des deux tables et des quatre entiers du gestionnaire.
Le test autonome vérifie blocage, saturation, changement de joueur et
ordre des mots. Le parcours isolé atteint la demande 25 du joueur 0.
Les actions du gestionnaire et le transport réseau restent incomplets.

## Tables communes des cartes

Le build autonome et le build mixte compilent directement
card_assets.c, card_lookup.c et card_readers.c depuis native. Ces 13
fonctions utilisent le même propriétaire DuelCardTables. Les interfaces
du système de fichiers et de gestion mémoire restent à fournir lors
de la liaison d'une application. Les déclarations FS et cache viennent
des en-têtes du dépôt. L’ancienne sonde fx de duel_probe.mk destinée aux
dialogues français ne compile plus. Après retrait de l’import obsolète
duel_hook, tests/duel_storage.c inclut le banc direct storage_check.c
sans ses en-têtes ni son archive. Ne pas compter ce test comme réussi.
Les outils duel_card_tables.py et duel_readers.py extraient les données
de test et adaptent encore certains appelants de la sonde. Ils ne
produisent plus les chargeurs ni les lecteurs C.

reaction_text.c traite les identifiants de texte séparément des
pointeurs de chaînes. Les tests fx comparent 24 textes construits
aux entrées DLG françaises, pour deux joueurs et quatre combinaisons
de bits des événements 6 et 25 et le cas sans réponse. Ce contrôle
ne vérifie ni la disponibilité des réponses ni le dessin de la fenêtre.

Le gestionnaire 022465d4 de reaction_step.c traite les deux réponses
après la pioche. Le mode 2 de 0229f9a4 filtre l'ouverture du panneau
selon la préférence et les options. Les 16 combinaisons du filtre
sont testées. Pour ces mains aucune fenêtre n'est demandée. La sonde
échoue explicitement si le moteur demande la fenêtre, la décision IA,
la liste ou l'une des quatre actions non reliées de PcReactionActions.

## Contrôles de la phase de préparation

standby_checks.c conserve les 4 contrôles initiaux et les 67 effets
dans l'ordre EUR. Les 43 fonctions qui transmettent une constante
n'ont qu'un paramètre utile. Le test compare chaque appel avec le
corps C original et les deux tables avec les relocalisations EUR.
Deux fonctions prennent un entier non signé. Des adaptateurs assurent
leur signature sans conversion de pointeur de fonction. 02267644
utilise directement players et slots. La liste de compilation partagée
pc/standby_units.mk contient 43 unités originales intactes.

```sh
python3 -B tests/check_standby.py "$ROM"
```

Ajouter GX_TEST_STANDBY_SCAN=1 à l'essai GX_TEST_REACTION réalise un
contrôle terminal sur le plateau issu de la pioche. La ligne 6
(02266c38) doit céder la main et reprendre avec scanIndex à 1, même
avec un cimetière vide. Ce test ne valide pas la commande de phase 13.

Le chemin de préparation intégré passe par pc_run_phase, pc_run_queue,
les six commandes de phase du dépôt et pc_standby_phase. La cible
autonome compile les 103 cas de Ov002_DispatchCommand. Les fournisseurs
manquants empêchent encore sa liaison complète. tests/queue_bridge.c
limite la sonde aux douze commandes dont elle possède les fournisseurs.
Les autres commandes provoquent un arrêt explicite. Les questions et
sélections de cible en préparation restent à relier.

phase_hud.c utilise BackgroundLoad et GX_LoadOBJ pour les deux sources
de tuiles. Le chemin de la phase de préparation, terminaison comprise,
dépasse les 32 octets du tampon original. La version PC vérifie les
deux chemins avant le chargement.

Phase principale et sélection
-----------------------------

pc/main_units.mk recense les unités originales et les adaptations
partagées avec la sonde mixte. main_phase.c conserve les transitions
du moteur. zone_actions.c manipule les pointeurs natifs des cartes. Les
appels encore absents (IA, combat et menus) interrompent la sonde.

Avec GX_TEST_MAIN=1 en plus des options de préparation, la sonde atteint
la sélection de type 2. Pour comparer les 43 mises à jour aux traces EUR
indépendantes, lancer depuis native/

    python3 tests/compare_standby.py --main build/{core-eur,queue-eur,main-natural,main-matched,main-delayed}.log

Les 43 états du moteur concordent. La commande 14 diverge une fois et le
bandeau deux fois à partir de 44441. Le test reste en échec pour ces écarts.

Avec GX_TEST_HAND_INPUT=1 la sonde lit les mêmes touches jusqu'à la
sélection de la quatrième carte. activation.c vérifie les onze premières
zones des deux joueurs. legacy_duel.c conserve les adresses EUR dans les
tables de données et résout les rappels connus à leur utilisation.
Les autres provoquent un arrêt explicite.

    python3 tests/compare_hand.py build/main-choice-eur.log build/hand-{natural,matched,delayed}.log

Le contrôle à compteur égal sélectionne la carte 4350 (action 3).
La graine naturelle donne la carte 4890 (action 7). La comparaison
globale échoue tant que les deux chronologies ne concordent pas.

Pose de carte et effets
-----------------------

Au commit cbfb4316f, les 744 objets de l’archive comprennent 563 unités
de src/overlay002, 57 de src/main, 122 du port C et deux objets de stockage. La compilation de ces
fichiers est indépendante de la reconstruction. L’exécution de la
sonde de duel nécessite encore les ressources privées et la liaison
mixte. Les fichiers de jeu, les références et les traces restent locaux.

Les commandes 80 et 34 utilisent les unités originales. board_message.c
et board_position.c partagent BoardMessage avec board_effects.c. Les
deux pointeurs de scripts et les deux pointeurs d’effets restent natifs.
Les fonctions de déplacement et de pose utilisent les mêmes 16 entrées.
Le rappel de fermeture libère l’entrée. Le banc enregistre la demande
sonore 146 et ne produit aucun son. Le troisième tableau de modèles
contient 174 entrées de 44 octets contrôlées par les relocalisations EUR.

Après la construction des tests de placement, depuis native, avec le
préfixe Wine initialisé et les captures EUR obtenues indépendamment

    (
      export GX_TEST_QUEUE=1 GX_TEST_SIXTH=1 GX_TEST_REACTION=1 GX_TEST_STANDBY=1
      export GX_TEST_MAIN=1 GX_TEST_HAND_INPUT=1 GX_TEST_PLACE=1
      cd build/replay/native/build || exit 1
      for mode in natural matched delayed; do
        (
          unset GX_TEST_MATCHED GX_TEST_DELAY_KEY
          if test "$mode" = matched; then export GX_TEST_MATCHED=1; fi
          if test "$mode" = delayed; then export GX_TEST_DELAY_KEY=1; fi
          ./placement-test && (cd win64 && wine placement-test.exe)
        ) >../../../place-$mode.log 2>&1 || exit 1
      done
    )
    python3 tests/compare_hand.py build/main-choice-eur.log build/place-{natural,matched,delayed}.log
    python3 tests/compare_place.py build/queue-eur.log build/place-{natural,matched,delayed}.log

Les deux comparateurs distinguent le contrôle à compteur égal de la
graine naturelle. Ils renvoient 1 en cas de divergence. Le dernier
contrôle compare 13 images de 44638 à 44650, avec neuf champs par image.
La pose face cachée suit encore son effet à la dernière image naturelle.
Ces contrôles ne vérifient ni le rendu des pixels ni un duel complet.

Fermeture du script de pose
----------------------------

Pour la graine naturelle, refaire la boucle ci-dessus avec
GX_TEST_RESOLVE=1, les variantes natural et deferred, et les journaux
resolve-$mode.log. Dans la variante deferred uniquement, définir
GX_TEST_DEFER_UPLOAD=1. Lancer ensuite

    python3 tests/check_place_release.py build/resolve-{natural,deferred}.log

Le contrôle retarde le service des transferts sans écrire dans le
modèle, le script ou la file des commandes. Les neuf transferts ont
lieu à 44649, le script se ferme à 44694, la commande se termine à
44696 et la sélection reprend à 44703. En différant les transferts
jusqu'à 44712, la sélection reprend à 44722. La carte 4890, copie 54,
reste face cachée en zone 7 et la main contient cinq cartes. Ce test
compare Linux à Wine avec une boucle de transfert sans limite de balayage.

### Activation à compteur égal

Après la construction mixte de placement-test, avec Wine configuré et
la référence indépendante disponible, lancer depuis native dans Bash

    (
      export GX_TEST_PLACE=1 GX_TEST_HAND_INPUT=1 GX_TEST_MAIN=1
      export GX_TEST_STANDBY=1 GX_TEST_REACTION=1 GX_TEST_SIXTH=1
      export GX_TEST_QUEUE=1 GX_TEST_MATCHED=1 GX_TEST_RESOLVE=1
      cd build/replay/native/build && ./placement-test && cd win64 && wine placement-test.exe
    ) >build/obj-check.log 2>&1
    python3 -Bu tests/meet_route.py ../../../orig/baserom_eur.nds --life >build/life-eur.log
    python3 -B tests/compare_life.py build/{life-eur,obj-check}.log
    python3 -B tests/compare_activation.py build/{queue-eur,obj-check}.log

Les deux comparaisons signalent encore des écarts par un code de sortie 1.
La file et le message divergent dès 44655. La valeur des points de vie,
le nombre affiché et les compteurs de cimetière sont exacts sur 252 images.
L’animation diffère de 44759 à 44761. La carte 4350 inflige 500 points
par effet. Le moteur débite les points à 44819, la carte rejoint le
cimetière à 44823 et la sélection reprend à 44839. Ce cas isolé ne
valide ni une attaque ni un tour complet dans le parcours normal.

### Vérifier la compilation directe

    bash tests/check_pc_checkout.sh
    python3 -B tests/direct_reach.py build/direct/host/libgxpc.a
    python3 -B tests/direct_reach.py build/direct/win64/libgxpc.a

Exporter ZIG si nécessaire. Le script Bash teste HEAD dans un clone
local temporaire avec caches vierges. Les deux analyses utilisent les
archives du répertoire courant construites par les commandes en tête
de document. Ajouter --list pour les chemins de dépendances par objet.

### Mesurer les dépendances du moteur

    python3 -B tests/check_record_layout.py
    python3 -B tests/check_frame_bindings.py "$ROM"
    python3 -B tests/link_frame.py

Seule la deuxième commande lit la ROM EUR. Elle contrôle la table des
quatre entrées et les quatre fonctions qui retournent immédiatement,
dont le rappel des files d’envoi et de réception. Elle vérifie également
les six phases et leur sentinelle, les deux filtres de préparation
et les 82 références des trois listes de fin de phase. Le premier contrôle
vérifie 313 destinations pour 7 040 octets de données héritées.

Le dernier test tente les deux liaisons depuis func_ov002_0229a98c.
Il renvoie 1 tant que la liaison échoue. Les chemins de dépendances
figurent dans build/frame-link/{host,win64}.tsv. Ajouter au besoin
`--mixed build/x86_64-linux-gnu/navigation.a` pour inventorier les
symboles de même nom dans le banc mixte. Cette archive reste exclue
de la liaison. La présence d’un nom ne garantit pas la compatibilité
des structures ou des signatures.

| Révision ou étape | Objets accessibles | Manquants après liaison |
| --- | ---: | ---: |
| 3d383c822 | 79 | 172 |
| 5c9859db4 avant répartition complète | 331 | 117 |
| File raccordée au répartiteur complet | 392 | 218 |
| 8d86d0405 avec les gestionnaires | 464 | 186 |
| 25c7bf69d | 485 | 166 |
| a9cd260b5 | 491 | 163 |
| 1bbdc36e1 | 498 | 156 |
| 455856de5 avec les six phases | 618 | 192 |
| 16180756d avec les trois listes | 665 | 194 |
| a676f1c7b | 668 | 191 |
| cbfb4316f | 681 | 186 |
| f3f058dc4 | 802 | 185 |
| 243d39369 | 890 | 181 |
| f4751ff71 | 1 211 | 170 |
| eb100e686 | 1 258 | 164 |
| 06744ddc0 | 1 461 | 189 |
| b1ef2e508 | 1 487 | 168 |
| 8bc9ef151 | 1 691 | 161 |
| cb27401f1 | 1 694 | 158 |
| 01101e007 | 2 222 | 156 |
| a028bf4ed | 2 244 | 140 |
| 8cfdf00a9 | 2 267 | 132 |
| 932853711 | 2 277 | 128 |
| 9c08dea0f | 2 346 | 126 |
| d5ee5077a | 2 364 | 115 |
| bd9c3256e | 2 462 | 93 |
| e835169a7 | 2 474 | 89 |
| d853c2d4d | 2 480 | 88 |
| 0dc3cb02f | 2 593 | 86 |
| 0d134e7c3 | 2 597 | 85 |
| 2484b93c8 | 2 599 | 79 |
| 1cfd8367c | 2 600 | 74 |
| 86edce60b | 2 633 | 58 |
| 7ef7c2ae8 | 2 643 | 52 |
| 109d1883e | 2 644 | 50 |
| 6b528c448 | 2 652 | 49 |
| 921fb220b | 2 656 | 48 |
| 05114e323 | 2 658 | 47 |
| 1b684828e | 2 661 | 46 |
| d70c76e0b | 2 664 | 45 |
| e8ddfbcf4 | 2 665 | 44 |
| 06c9d8011 | 2 678 | 43 |
| cbfc23263 | 2 679 | 73 |
| a1e7df4cc | 2 680 | 67 |
| 2935f457a | 2 685 | 61 |
| b8670afb8 | 2 690 | 60 |
| 87fa601ff | 2 691 | 56 |
| 4ba016b26 | 2 699 | 55 |
| 5a8093b36 | 2 699 | 55 |


Le relevé initial de 174 comptait aussi les références au runtime.
À 1cfd8367c, nm relève 92 externes sur Linux et 93 sur PE.
Les deux éditeurs de liens signalent les mêmes 74 absences du jeu.
Le démarrage CRT Windows réclame aussi WinMain. Le classement par
préfixe donne 44 fonctions d’affichage du duel, 8 scripts, 7 services,
6 fonctions graphiques, 4 de texte, 4 de son et un stockage de menu.
Depuis 7ded957a8, 129 symboles ont été résolus et 17 autres sont devenus
nécessaires. Ce décompte ne couvre pas les rappels indirects non liés.

Le test de 0x10fe choisit la cible opposée et met en file la commande
0x25 pour 500 dégâts. Il ne fait pas évoluer les points de vie. Les
tests de réponse exercent les deux joueurs et les choix de posture,
le refus et la reprise de sélection. Le décodage de huit commandes
utilise des paquets en mémoire. Le transport hors ligne signale
l’absence de connexion et refuse explicitement les modes sans fil.
Les deux nouvelles tables de réponse de l’IA ont 93 et 202 entrées.
Le contrôle EUR vérifie leurs mots et relocalisations. Les tests C
appellent des prédicats avec et sans contexte et parcourent les tables
avec un terrain vide. Tous les effets individuels restent à vérifier.

Les champs de clavier, les victoires et les identifiants d’adversaires
sont partagés dans la même allocation de scène. Les tests lisent
les résultats par les consommateurs du jeu. Le stockage Save couvre
la partie déclarée dans scene2d.h, sans persistance. Les angles de
terrain et les deux matrices OAM utilisent la même quantification Q12.
Les essais EUR vérifient les 4 096 couples de duel-fx.bin ainsi que les
douze références de phase de duel-records.bin préparées par duel_probe.py.

Les 81 gestionnaires Ov002_Command sont compilés. Le contrôle C couvre
la copie par octets, les deux joueurs, les piles, le mélange, les compteurs,
les effets et les destinations de pioche avec une petite table de test.
Dans la ROM EUR, l’appel à 021c37c4 conserve le nombre de cartes du deck
supplémentaire renvoyé par 021ba1e8. La carte Fusion retourne chez son
propriétaire, même si l’autre joueur tente de la prendre en main.

Le parcours mixte utilise encore un répartiteur partiel et s’arrête
avant 0229a98c (sortie 11). Le point d’entrée direct ne peut pas encore
être lancé. Les répartiteurs de phase, de combat, de tour IA et
d’écran 0229ade0 compilent. Des gestionnaires d’effets, le menu
0229f9a4, les scripts et le transport multijoueur restent à raccorder.
Aucun tour jouable ni aucune attaque en partie ne sont validés.

### Requêtes et invocations de l’IA

Les 23 opérations de 0226a928 utilisent le même état de duel. Les références
EUR des 13 filtres de la main et du terrain restent des entiers dans les
données. Seul le registre de fonctions de pc/request les convertit en
rappels typés. Les appels non reconnus s’arrêtent explicitement. Le test
supplémentaire `make -f pc.mk test-request-dispatch` vérifie les requêtes
18 et 21 des deux joueurs et quatre modes de fermeture de fenêtre.

Les cibles test-eur et test-eur-windows exercent directement 0227f03c et
0226b73c, les deux modes de départ de la main et le tirage aléatoire.
Elles testent aussi les décisions d’invocation 02285e28 et 022864d0, les
cinq emplacements de monstres des deux joueurs, les statistiques après
sacrifice, les quatre matériaux de fusion et le refus d’un mauvais matériau.
Les essais d’invocation restaurent les deux rangées sans écraser les autres
emplacements. Ces contrôles isolés ne valident pas le déroulement d’un tour.

### Combat et choix de cartes

À d5ee5077a, l’archive de 2 408 objets contient 893 unités originales
d’overlay, 92 de main, 1 421 du port C et deux objets de stockage.
Les tests C utilisent les mêmes objets. Ils exercent les filtres de
cible et de sacrifice, le changement de copie ou de compteur, l’attaque
directe dans le contrôle des participants, deux enregistrements de dégâts
et leur redirection, sur les deux côtés. La résolution complète des effets
n’est pas liée. Les choix de Big Eye et Ancient Telescope
sont contrôlés sur des decks de zéro à six cartes. Les appels 02259a94
et 02259ac0 vérifient la sélection de la copie et du joueur.

Le contrôle EUR compare les 25 entrées de combat et d’IA, les deux
filtres, les neuf petites entrées IA, les 391 entrées de listes, les
615 des tables 022c9038, 022c9250, 022c9508 et 022c9ad0 et les 27 invocations spéciales avec leurs 54 rappels.
Il contrôle les tables sources, sans conclure que chaque branche
est exécutable. Pour les listes, Clang vérifie les 234 définitions
void(int,int,int). Dix sont compilées depuis les sources DS, 188
ajoutent seulement des paramètres explicitement ignorés, 36 nécessitent
d’autres adaptations. Les cinq lecteurs du propriétaire de l’effet
emploient un pointeur natif commun. Les contrôles imbriqués restaurent
le propriétaire précédent. La table d’invocation partage les mêmes
pointeurs typés entre le lecteur d’éligibilité et le choix de l’action.

### Évaluation d’une attaque

Dans la projection sans rôles supplémentaires à 01101e007, 179 des 227
candidats sans alerte ont compilé tels quels sur les deux cibles.
Quatre fournissaient directement un symbole manquant. Les autres
dépendaient de chemins plus profonds. Le lot a gardé les fournisseurs
nécessaires et corrigé des erreurs que le relevé initial ignorait.

Les cinq modules communs de statistiques dans pc/attack utilisent
Ov002CardStats avec des pointeurs natifs. La cible 5 indique une attaque
directe. Le lecteur EUR lit alors la ligne suivante avant de vider les
statistiques du défenseur. AttackStatsBank expose aussi la dernière
ligne de 44 octets. Les tests vérifient sa limite contre 022cd71c.

Dans test-eur, la carte 4007 attaque en simulation interne de décision
de l’IA. L’estimation vaut 3 000 sans défenseur, 1 800 contre 4009,
puis 2 200 si 4008 est aussi présente en attaque. Passer 4008 en défense
rétablit le choix de 4009. Les deux côtés sont testés, avec restauration
de la bataille et sans changement des points de vie. Ce test ne passe
pas par le tour interactif. Le banc de stockage vérifie les commandes
de retrait, le mot de réaction et la fin d’une cascade de deux cartes
qui se désignent mutuellement.

La vue historique D016C représente le champ 0x1d10 par un pointeur.
Sur x64, elle décale les accès suivants de quatre octets. Les lecteurs
021b0930, 022647c8, 022648c8 et 02259774 utilisent désormais Ov002Duel.
Avant correction, le sacrifice de 4008 écrivait 4008 dans selectedCopy.
Les tests vérifient l’identité et la copie, les champs voisins, le
refus d’une main sans cible valide et deux parcours de scanIndex.
La mise à jour de idle dans 021b0930 reste à exécuter dans le jeu.
Les appels EUR 0228dd84 et 0228de34 renvoient directement le résultat
de Ov002_CountListableCards, vérifié dans les instructions de la ROM.
Ils utilisent une signature entière commune sans conversion de rappel.

### Audit hors compilation

    python3 -B tests/ast/list_contracts.py
    python3 -B tests/ast/closure.py --effects --out build/post-fits-all

La première commande utilise Clang (LLVM_ROOT configurable). La seconde
lit les deux inventaires COFF de build/raw34 et build/raw34/closure,
l’inventaire build/ast-review/inventory.tsv et l’archive Windows locale.
Elle écrit providers.tsv et blocked.tsv. Aucun ancien objet ne passe
à l’éditeur de liens. L’exploration donne priorité aux définitions
directes puis aux fournisseurs uniques. Elle exclut les routines du
runtime reconnues. Les objets directs découverts par des chemins
hypothétiques peuvent donc être plus nombreux que dans la liaison réelle.

À 1cfd8367c, cette projection avec --effects atteint 2 602 objets directs, 1 334
candidats dont 342 sans alerte recensée et 171 noms sans résolution
unique. Le relevé trouve les 234 gestionnaires de listes et les 104
de la table 022c9ad0. Les quatre tables de décision de l’IA totalisent
192 gestionnaires distincts. Le lecteur 02297158 passe une carte et un
second argument nul. Les adaptateurs de pc/ai sont réservés à ce
contrat. 161 incluent directement leur unité C d’origine. Les tests
couvrent notamment le décompte des noms équivalents, le seuil de 500
points de vie, les deux modes de Shifting Shadows et les limites de deck.
Le sélecteur 0228c864 ne tire aucun nombre aléatoire avec zéro ou une
cible. Le test à deux cibles vérifie la graine après un seul tirage et
le choix selon les scores de 0228d95c. Ces tests isolés ne démontrent
pas l’exécution des 192 gestionnaires dans un duel.

Les quatre tables d’effets regroupent 1 706 enregistrements EUR de
24 octets. Les cinq rôles demandent respectivement 608 résolutions,
189 filtres, 500 contrôles d’activation, 125 débuts et 74 choix distincts.
Le contrôle compare les cartes et les cinq rôles aux mots et aux
relocalisations EUR. Les identifiants du catalogue sont propres au
processus et ne doivent jamais être sérialisés. Les tables C lient les 189 filtres et
les 500 contrôles d’activation. L’option --effects inclut les trois
autres rôles dans la projection. Leurs identifiants ne suffisent pas
pour les exécuter.

### Vérifier les listes et les rituels

Depuis native avec la ROM privée, préparer les données séparément.

```sh
python3 -B duel_probe.py "$ROM"
make -f pc.mk test-eur
make -f pc.mk WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar" test-eur-windows
```

Ov002_EffectFitsSlot, Ov002_CanActivateEffect et Ov002_ListCards
s’exécutent sur les deux cibles. Link_Send accepte le mode local et
interrompt explicitement les modes réseau non pris en charge.
Le test EUR contrôle 3 040 × 64 bits de catégorie. Sur un cimetière
préparé pour chaque joueur, la liste 0x1935 passe de une à deux cartes
avec l’effet précédent. Cette clé de script ne désigne pas une carte
jouable dans la table EUR. Le monstre 4366 seul ne suffit pas au
rituel 4677. Ajouter 4007 permet le sacrifice. Le contrôle vérifie
aussi les lectures croisées aux positions 127 et 0 du tampon circulaire.
Ces tests isolés passent sous Linux et Wine et sous Linux avec
AddressSanitizer et UndefinedBehaviorSanitizer. Ils ne couvrent ni
les 500 appels individuellement ni la résolution du rituel 02247b6c.

### Essai de migration hors compilation

Sur un clone de 25c7bf69d, Clang LibTooling 20 a reconnu les deux
paramètres pointeurs de la copie 0229cd70 dans MoveSlot,
ShuffleMonsterSlots et SwapSlots. La règle vérifiait les signatures,
les appels directs et le type de chaque opérande avant de retirer
huit conversions vers int. Elle a conservé la taille passée en troisième
argument. Les 78 autres gestionnaires sont restés inchangés.
Le C coïncide avec la version manuelle à une ligne vide près. Les tests
passent sur les deux cibles. La règle expérimentale reste hors du build.

### Inventaire Clang facultatif

    LLVM_ROOT=/usr/lib64/rocm/llvm bash tests/ast/check.sh

Utiliser une installation de développement LLVM avec clang++, llvm-config,
LibTooling et les bibliothèques partagées clang-cpp et LLVM. Essai sous
ROCm LLVM 20. Le contrôle s’exécute depuis native. Il ne modifie aucun
fichier source. Il écrit dans build/ast-review les diagnostics, les
déclarations, les appels, les conversions et les champs pointeurs.
contracts.tsv énumère les noms dont les types divergent. Les différences
de signe, de structures locales et de prototypes exigent une relecture.

Sur les 3 788 unités EUR, Clang a produit 3 726 arbres exploitables.
Les 62 unités en erreur restent exclues. Les 750 conversions pointeur
vers entier et 568 dans l’autre sens sont des candidats à examiner.
Le relevé compte aussi 95 conversions de pointeurs impliquant des fonctions
et 18 champs de rappel. Ces catégories peuvent se recouvrir.

Les trois listes de fin de phase contiennent 75 fonctions distinctes.
Avant adaptation, 30 unités compilaient, dont deux avec un paramètre
joueur pris pour un pointeur. Les 45 autres échouaient sur chaque cible.
La règle vérifie 44 délégations à un appel direct, avec types, arguments
et constantes bornées. Elle refuse les 31 autres cas. Une adaptation
manuelle utilise Ov002Player pour 02263b54. Le contrôle compare les
propositions en mémoire au C relu et versionné. Aucun résultat de l’outil
ne sert d’entrée au build.

Le test C exerce les trois décomptes 02264fcc, 02264fe4 et 02264ffc sur
les deux côtés, les 256 indices de liste et le passage des cinq cibles
locales au tampon circulaire de 128 entrées. L’indice stocké par 021afb64
occupe quatre octets. Le test vérifie que le compteur voisin reste intact.
La construction de la liste complète attend notamment la table des 391
fonctions 022cad34 et la sélection adverse 0227f03c.

### Lecture des ressources du duel

Depuis native, avec MinGW-w64 et Wine, préparer les données privées
puis lancer les deux tests avec les mêmes fichiers. La première commande
Python produit seulement duel-records.bin, pc-scripts.bin, sfx.bin et
archive-check.txt dans build. Elle ne modifie aucune source.

```sh
export ROM=/chemin/vers/baserom_eur.nds
python3 -B tests/prepare_duel.py "$ROM"
make -f pc.mk RESOURCE_DIR=build test-resources test-resources-windows
```

Le lecteur C ouvre directement la ROM EUR et ses 5 152 fichiers.
Il vérifie le code AYXP et les tables de noms et de plages.
Le test peut fonctionner sans story-card.bin. Le fichier sfx.bin sert
à comptabiliser les lectures. La restitution sonore reste à intégrer.

Le test charge les tables via CardData_Load, vérifie les 1 460 miniatures
par lecture indépendante dans la ROM et contrôle les marques en mémoire.
Il teste aussi la décompression et les durées de vie de deux copies du
curseur. La sauvegarde sur disque et l'affichage en jeu restent à vérifier.

Le test requiert aussi build/duel-records.bin pour les noms de ressources.
Il vérifie le transfert vers les deux banques OBJ, les tuiles et palettes
de dialog_base, les portraits et leurs compteurs ainsi que les six phases.
Les miniatures compactes conservent la taille de la première image avec
palette. La lecture se borne à chaque bloc présent dans le fichier.
Les vues de métadonnées de sprites empruntent la mémoire du fichier.

### Scripts et ouverture du duel en C direct

Sans option, script_pack.py prépare build/pc-scripts.bin
depuis la ROM privée. Ce fichier de 267 596 octets reste local. Le lecteur
C valide le CRC, les 5 694 sites de relocalisation et les bornes des
tables avant de publier les références. Sur 83 emplacements, 81 sont actifs
dont les deux scripts du plateau, les effets, la vue de carte et les deux
scripts de combat. Les tests de ressources distinguent un opérande valide
de la copie de son contenu à une autre adresse.

Pour les quatre scripts de la boutique, créer un fichier distinct depuis
native après avoir défini ROM et construit les deux cibles resource-eur.

```sh
python3 -B script_pack.py "$ROM" --shop build/shop-scripts.bin
build/direct/host/resource-eur "$ROM" build/duel-records.bin build/shop-scripts.bin
wine build/direct/win64/resource-eur.exe "Z:$(realpath "$ROM")" build/duel-records.bin build/shop-scripts.bin
```

Le format GXS3 occupe 271 476 octets, CRC 620042b0, avec 5 768 références
et 348 parties. Chaque processus garde son format pour préserver les
pointeurs actifs. Les tests chargent et libèrent les quatre scripts,
exercent les neuf modèles avec Object3d et décodent sept géométries.
Le parcours d'achat ci-dessus vérifie l'ouverture. La fidélité visuelle reste à mesurer.

Pour les listes de cartes, préparer le paquet privé avec
`python3 -B script_pack.py "$ROM" --cards build/achat/pc-scripts.bin` dans un dossier neuf.
GXS4 comprend la boutique et les scripts de cartes (306 824 octets,
CRC edbd223b, 6 832 références et 723 parties). GXS2 et GXS3 restent
lisibles. Le test de ressources ouvre, démarre et libère les douze
scripts et contrôle les 125 chemins et neuf modèles supplémentaires.

Le test `deck-test` contrôle aussi les deux modes de liste, la sélection,
le transfert vers la réserve et les cartes liées. Le mode 10 lance
l'éditeur local par la scène de la chambre. La branche Wi-Fi est
distincte et n'est pas prise en charge.

Depuis `native`, après le test d'achat ci-dessus, réutiliser le dossier
`build/achat` créé avec `--cards`. Garder la sauvegarde source séparée.

```sh
cd build/achat
python3 -B ../../tests/deck_campaign.py "$ROM" parcours/host-buy/host.bin edition
cd ../..
python3 -B tests/mail_reference.py "$ROM" build/achat/parcours/host-buy/host.bin build/achat/edition/input build/achat/reference-deck --deck-save
cd build/achat
python3 -B ../../tests/deck_campaign.py compare edition reference-deck
```

La commande intermédiaire utilise uniquement l'oracle de test local.
Le parcours choisit le disque puis le coffre, ajoute la carte 4828
et valide les 41 cartes. Après retour dans la chambre, le lit enregistre
la troisième génération. Chaque cible relit la copie de l'autre et rejoint
le duelliste 70. Le test contrôle le contenu après mélange et après la
pioche de cinq cartes, dont 4828. Les 262 144 octets persistants concordent
avec la DS. La navigation et les écrans divergent encore pendant les
chargements. La consultation des recettes est testée plus bas. La saisie
de noms depuis l'éditeur demande encore des essais interactifs.

Sur ces 756 images, le nombre de pixels différents est passé de
17 754 303 à 4 698 275 en haut et de 19 735 036 à 2 927 459 en bas.
Les corrections portent sur la destination des cartes de tuiles,
les palettes étendues et le mélange des couleurs 3D sur six bits par
composante avant la sortie RGB555. Seules quatre paires sont exactes.
Les comparateurs donnent aussi les totaux par écran pour mesurer
les changements sans décaler les captures.

### Activer la carte sauvegardée

Depuis le dossier GXS4 de la boutique, après le parcours `edition`,
utiliser une nouvelle destination. Les fichiers de test sont distincts
des sauvegardes d’origine.

```sh
python3 -B ../../tests/deck_play.py "$ROM" edition combat
cd ../..
python3 -B tests/mail_reference.py "$ROM" build/achat/edition/host.bin build/achat/combat/input build/achat/combat-eur --deck-play
```

Sur le parcours démarrant au titre sans les logos, les deux cibles
activent Ectoplasmer, invoquent Kanan, attaquent la carte 4106 et
atteignent la deuxième phase principale. Le test vérifie la présence
de 4828 sur le terrain, pas la résolution de son effet en fin de tour.

La capture EUR indique séparément si le duel a été atteint. Sur les
7 700 mêmes entrées, elle manque la rencontre. À la sortie du titre
(tick 202), le compteur qui initialise le générateur de la carte vaut
690 sur DS et 209 au départ direct sur PC. Le duelliste 70 se trouve
en (296, 360) sur DS et (296, 408) sur PC au tick 900. Cette différence
interdit de valider ce combat contre la référence.

Démarrage complet et contrôle du compteur

Depuis le même répertoire privé, utiliser un nom de sortie inexistant.

```sh
python3 -B ../../tests/boot_encounter.py "$ROM" edition/host.bin demarrage
GX_TEST_BACKUP_NEW=essai.bin wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin --boot-test=edition/host.bin
```

`--boot` démarre sans sauvegarde initiale. Les deux options passent par
les logos d’origine. Le test différentiel horodate les entrées avec le
compteur logique EUR observé, sans écrire dans le compteur ni dans le
générateur du port. Le titre commence à 488 et la graine vaut 690.
Avec les anciennes touches, les deux versions manquent la rencontre.
Sur un autre trajet, Bas est relâché 16 trames plus tôt. Les deux
versions entrent en duel à 2064. Sur Linux et Wine, 483/489 paires
d’images des logos concordent. Le démarrage complet rend la main entre
les étapes de chargement du plateau pour lire les commandes à chaque
itération du jeu, y compris pendant les deux initialisations de l’overlay.
Le départ rapide garde sa numérotation historique. Les 1 810 états de
combat comparables concordent sur 22 valeurs chacun (tour, joueur,
phase, taille de main, points de vie, sélection, action et emplacements
du joueur). Ce contrôle exclut les trames ambiguës et ne garantit ni
la parité graphique du duel ni les effets de fin de tour.

Recettes dans l’éditeur

Depuis le même dossier de test, avec une copie de la sauvegarde après
achat, lancer le test dans un répertoire inexistant.

```sh
python3 -B ../../tests/recipe_campaign.py "$ROM" achat/test.bin recettes
```

Chaque cible ajoute la carte 4828 puis enregistre une recette de 41 cartes
par le menu. Chaque essai suivant recharge le fichier de l’autre cible.
Le test contrôle le retour des 41 cartes dans l’éditeur, l’annulation sans
écriture et la suppression limitée à la signature. Pour comparer la DS,
passer un quatrième argument contenant les sous-répertoires `save`,
`load`, `cancel`, `delete` avec leurs fichiers `input` et `eur/device.bin`
de `mail_reference.py --deck`. Les trois derniers démarrent chacun avec
la sauvegarde EUR du premier essai.

Préparation du deck de scénario

`python3 tests/solo_inventory.py "$ROM"` vérifie la présence des commandes
des scripts BSC dans la table C. Il ne prouve ni leur accessibilité ni
leurs effets. CH14_3_0 demande le mode 10 du script (scène 12).
Compiler `make -f tests/title.mk build/direct/host/tune-test`, puis lancer
`build/direct/host/tune-test "$ROM" pc-scripts.bin copie.bin` avec GXS6 et
la copie du jour 2 après la défaite initiale. Refaire avec `edit` en dernier
argument. Depuis la sortie préparée de l’Académie, Linux et Wine reviennent
à l’image 500 avec 43 ou 42 cartes pour le duel et les 40 cartes personnelles
intactes. Le chapitre entier et le rendu EUR restent à vérifier.


Victoire naturelle, retour et sauvegarde du jour 3

Depuis le dossier GXS6, après le test FLIP ci-dessous, lancer
`python3 "$NATIVE/tests/victory_campaign.py" "$ROM" "$PHARE/host.bin" flip victoire`.
Le banc utilise des copies exclusives, compare les deux sorties et recharge
la génération 4 sur les deux cibles. Pour mesurer séparément les récompenses,
`python3 "$NATIVE/tests/mail_reference.py" "$ROM" "$PHARE/host.bin" victoire/ds-pads victoire/eur --rewards`.
Le duel 69 se termine au tour 9, 8000/0, +78 XP et +411 DP. Les deux
sauvegardes PC sont identiques. Six octets sur 6924 diffèrent de la DS
(temps de jeu et adresse temporaire). À entrées recalées, la ligne 117
apparaît à 23328 des deux côtés. A interrompt le décompte PC à 23596,
le total passe à 118 à 23597 contre 23718 sur DS. Fermeture à 23744
contre 24224. La cause de l'écart d'entrée reste à vérifier.
Le retour depuis le démarrage complet prend une itération distincte après
la libération des objets 3D, les deux écrans 2D restent actifs.

Weekend et chapitres 4 et 5

Après le test de nuit ci-dessous, en partant de la génération 8
`python3 "$NATIVE/tests/chapter_four.py" "$ROM" retour/host.bin g9 g10 g11 g12 g13 g14 g15 g16`
vérifie les sauvegardes jusqu’au chapitre 5/4, les compteurs des adversaires,
l’XP et les DP. Les générations 9, 11, 13 et 15 utilisent title-run.
Les autres utilisent campaign-test pour huit fins de duel accélérées.
Le passage 5/1 vers 5/2 exige deux victoires contre chacun des ID 65 et 66,
le délai de trois jours et le retour nocturne. L’événement 1 est ensuite
accessible au sud. Aucune écriture de chapitre ou de compteur par le banc.

Pour le passage du jour 9 au jour 10 à partir de la génération 12
`python3 "$NATIVE/tests/chapter_four_eur.py" "$ROM" g12/host.bin mercredi`
compare les deux cibles aux lectures de la DS sur une copie privée.
Les contrôles sont indexés par le compteur observé. Retour en chambre à 5837,
6153/6791 paires identiques et 6 octets différents sur 6924 (temps et adresse).
Les deux scripts acceptent --verify pour contrôler les sorties existantes.

Examen en campagne et chapitre 7

Ajouter `g17 g18 g19` à la commande chapter_four.py pour atteindre
le chapitre 7/1. Après quatre victoires accélérées le dimanche contre 8 et 9,
le jeu lance l’examen le lundi (g18, title-run sans accélération). Le test
vérifie que les dix questions vues, les deux réponses justes et les deux
compteurs sont conservés dans g18 et g19. La génération 19 comprend le
duel accéléré du lieu 107. Niveau 5, 610 XP, 13712 DP.

`python3 "$NATIVE/tests/quiz_campaign_eur.py" "$ROM" g17/host.bin examen`
repart du dimanche sur les trois cibles avec les entrées physiques de la DS
recalées sur son compteur. Examen à 5925, retour à 11372. Sur 5436 instants
uniques, 5418 écrans hauts, 5429 bas et 5411 paires concordent.
Score 5/10 en choisissant la première réponse. Avec un autre dossier
et l’option `--timeout`, toutes les touches sont relâchées dès l’entrée.
Les dix réponses DS valent 65535. Score 0/10 et retour à 17260.
Sur 11324 instants uniques, 11306 hauts, 11321 bas et 11303 paires
concordent. Premier écart à 5960 dans les deux cas. Ce test indépendant
ne réécrit pas la sauvegarde et ne compare pas les compteurs persistants
de la DS. L’option `--verify` relit les captures existantes.

Ajouter `g20 g21 g22 g23` après `g19` pour poursuivre jusqu’au chapitre 10/1.
Les six victoires supplémentaires sont accélérées dans le banc uniquement.
Le jeu reprend le propriétaire du script depuis la pile de scènes. La même
table vérifie la chambre (6), la carte (4) et l’Académie (8). En g22,
le duel retourne à l’Académie à 19186, puis la carte revient à 22860.
Les traces Linux et Wine et les sauvegardes concordent jusqu’au niveau 6,
286 XP et 15828 DP. La comparaison DS de ces quatre étapes reste à faire.

Ajouter ensuite `g24 g25 g26 g27` pour rejoindre le chapitre 13/1. Le banc
vérifie le lieu 103, Blair au nord, le duel de la chambre le lendemain
et la rencontre de Chumley à l’ouest. Trois duels accélérés, puis une
rencontre sans duel avec `title-run`. Le niveau 6, les 628 XP et les
16284 DP sont conservés entre les deux dernières sauvegardes. Ces quatre
étapes sont vérifiées sous Linux et Wine.

`python3 "$NATIVE/tests/quiz_campaign_eur.py" "$ROM" g26/host.bin chumley --chumley`
repart de la même sauvegarde sur DS EUR et sur les deux cibles natives.
Le recalage des entrées sur le compteur DS place Chumley en (216, 328).
La DS passe à 13/1 à 5063. Les relevés PC encadrent ce passage entre
5040 et 5070. Sur 9084 images uniques en mode carte, 7460 écrans hauts,
9047 bas et 7448 paires concordent. Premier écart à 1065.
Les deux sorties natives sont identiques sur les 10177 images.

Du niveau 6 au chapitre 14

Depuis le même dossier de test avec GXS6, employer des répertoires neufs.
La commande accepte aussi un préfixe de la liste de sorties.

`python3 "$NATIVE/tests/chapter_thirteen.py" "$ROM" g27/host.bin g28 g29 g30 g31 g32 g33 g34 g35 g36 g37`

Ajouter `--verify` pour contrôler les traces et les sauvegardes déjà produites.
Les générations 28 à 34 comprennent 39 victoires accélérées et un examen.
Les conditions du moteur ouvrent le chapitre 13/3 après le passage au niveau 9
et le retour de nuit le samedi. Le dimanche, g35 conserve le chapitre 13/4
avant Titan. La victoire accélérée lance le chapitre 14. Après l’examen
suivant, g37 conserve le chapitre 14/3, le niveau 9, 196 XP et 40782 DP.
Les contrôles portent sur les entrées, les traces Linux et Wine, les fichiers
complets, les générations et leurs CRC, les gains, les victoires et les examens.
Ces 40 fins accélérées ne valident pas les stratégies de duel.

Ajouter `g38 g39 g40 g41 g42 g43 g44 g45 g46 g47` à la commande pour poursuivre
avec le deck temporaire de 43 cartes, la quatrième destination de l’Académie,
les événements de l’est et du sud, le phare et la centrale. Six fins de duel
sont accélérées sur ces dix sauvegardes. L’examen du jour 36 porte le bilan
cumulé à 13 bonnes réponses sur 40. Le jour 38 se termine au chapitre 17/4
avec 818 XP et 41624 DP. Ces étapes sont vérifiées sur Linux et Wine.
Les témoins DS de défaite ci-dessous couvrent deux embranchements distincts.

Du chapitre 17/4 aux matchs de l’Académie

Dans le même répertoire de test, conserver la copie g47 en lecture seule.
La commande suivante utilise l’expansion des accolades de Bash.

`python3 "$NATIVE/tests/chapter_eighteen.py" "$ROM" g47/host.bin g{48..66}`

Ajouter `--verify` pour contrôler les journaux et sauvegardes existants.
Les 19 sauvegardes successives atteignent le chapitre 23/1 au niveau 13,
avec 1970 XP et 100552 DP. Linux et Wine donnent les mêmes traces et
sauvegardes. Les deux retours à l’Académie en g62 sont aux images 10384
et 16124. Le test vérifie les deux compteurs enregistrés des examens
séparément dès qu’ils divergent en g59. La progression inclut 86 fins de
duel accélérées dans le banc de tests. La comparaison DS reste à faire.
Prolonger la liste jusqu’à `g{48..81}` pour atteindre le chapitre 27/1.
Sur ces 34 jours, 128 fins de manche sont accélérées, les jours sans
duel utilisent le lecteur ordinaire. Le neuvième examen porte le bilan
à 33/90. Au jour 72, le niveau est de 15 avec 1058 XP et 129894 DP.

Le match de g74 passe par le terrain officiel. Le score est de 1–0 à
15182. Le menu de réserve s’ouvre et se ferme sans changement de cartes.
L’adversaire commence la seconde manche. Le score passe à 2–0 à 17840,
puis le jeu revient à l’Académie. La fiche 5 de l’adversaire 75 gagne
deux victoires du joueur et une rencontre. Les 292 octets du deck
personnel restent inchangés. Le test vérifie les scores et les transitions
sous Linux et Wine. Le déplacement de cartes dans la réserve, une
troisième manche, la mort subite et la parité DS de ce match restent
à vérifier. Le module de réserve réutilise les écrans de l’éditeur et
le stockage du duel. Aucun échange entre joueurs n’est activé.

Du Colisée au chapitre 31

`python3 "$NATIVE/tests/chapter_twenty_seven.py" "$ROM" g81/host.bin g{82..89}`

Sur des copies distinctes, le test rejoint le Colisée deux jours de suite,
passe par le dortoir, le phare et le dortoir abandonné de nuit. Les quatre
victoires contre les adversaires 54 à 57 utilisent le banc accéléré. Les
autres jours passent par `title-run`. Les sauvegardes et traces concordent
sous Linux et Wine. Le jour 79 se termine au niveau 15 avec 1759 XP,
130867 DP et 36 bonnes réponses sur 100. Ajouter `--verify` pour relire
les sorties existantes. Aucune parité visuelle DS déduite de ces tests.

Pour prolonger la même série, utiliser `g{82..107}` depuis g81. Les
générations 90 à 101 font progresser le joueur au niveau 18. Le banc
attend désormais le signal du moteur au chapitre 33 avant de ramener les
LP adverses à zéro. Le contrôle recherche les cartes 6564, 6563 et 6565
sur le terrain adverse au tour 7 avant ce signal. La dernière rencontre
commence huit images plus tard pour varier la pioche. Aucun changement
du générateur aléatoire. La victoire reste accélérée dans les trois cas.
Relecture Linux et Wine jusqu’à g107 (34/1, 1496 XP, 189419 DP).

Du chapitre 34 aux crédits et à la reprise

Depuis le répertoire GXS6 privé, avec les deux versions de `campaign-test`
et `title-run`, lancer les commandes suivantes. Pour le contrôle de fenêtre,
construire aussi `make -f pc.mk duel-windows build/direct/win64/window-keys.exe`.
Les répertoires de sortie doivent être neufs. Ajouter `--verify` pour contrôler
les traces existantes.

```sh
python3 -B "$NATIVE/tests/chapter_thirty_four.py" "$ROM" g107/host.bin g{108..128}
python3 -B "$NATIVE/tests/clear_continue_eur.py" "$ROM" g127/host.bin tournoi --final
python3 -B "$NATIVE/tests/clear_continue_eur.py" "$ROM" g128/host.bin reprise --window fenetre
```

Les 21 sauvegardes consécutives g108 à g128 et les traces concordent sous
Linux et Wine. Le banc accélère dix manches, dont deux matchs 2–0 à
l’Académie. La fermeture de chaque écran de réserve laisse le deck intact.
En g128, les crédits commencent à 26323, la sauvegarde de fin à 33911,
le titre revient à 34584, puis la chambre à 34840. Le drapeau de fin
(masque 0x8000) est présent dans les deux copies décompressées. Chapitre
45/1, niveau 18, 3310 XP, 193376 DP et 50 bonnes réponses sur 140.

Les deux contrôles EUR utilisent des copies privées et les entrées observées,
sans accélérer les duels. Le premier s’arrête après la distribution du
premier match. Début du duel à 5893 des deux côtés. Sur 1880 états observés,
1850 concordent pour les 22 champs. Les cinq cartes arrivent cinq images
trop tôt à partir de 6972 et le changement de phase à 7066 au lieu de 7071.
6188/8057 paires identiques, dont 836/2688 en duel, premier écart en duel
à 5896. Ni la victoire ni les crédits eux-mêmes ne sont comparés à la DS.

Le test `review-submit` couvre les coordonnées fractionnaires, dont les
demi-pixels négatifs. L’arrondi EUR à 0207f934 rétablit 97 paires sur le
parcours du tournoi (7 en chambre, 12 sur la carte et 78 en mode 8).
Le comparateur vérifie aussi un minimum de paires identiques par scène.

La ROM EUR reprend la sauvegarde PC en chambre à 692 et sur la carte à
1066 comme les deux cibles. 1193/1195 paires identiques. Les écarts touchent
le haut à 1000 et le bas à 1078. La fenêtre de gx-duel.exe sous Wine reçoit
1692 échantillons par messages Win32, passe par les scènes 1, 2, 6 et 4
et ne change aucun octet du fichier de test. L’indice de fenêtre commence
à 1. Le test vise uniquement son processus enfant. Windows physique reste
à vérifier.

Sur la chaîne g5 à g128, les 124 journaux et sauvegardes concordent sous
Linux et Wine. Le banc compte 316 fins de manche accélérées. La campagne
reste à rejouer sans accélération. Le binaire de distribution e7742c4f3
a également passé la reprise en fenêtre depuis une extraction propre des
sources et des caches Zig neufs (5401 objets, 134 s, aucune invocation Python).

Pour contrôler les points d’entrée solo, lancer depuis native
`python3 -B tests/solo_inventory.py "$ROM" build/direct` après compilation
des deux archives. Ajouter la sauvegarde g4, puis les 124 dossiers g5 à g128
dans l’ordre, et répéter `--extra chemin/host.log chemin/win.log` pour les
essais annexes. Les fichiers .bin voisins sont les images de sauvegarde.
Les 23 points d’entrée ont un fournisseur unique dans chaque archive.
Onze viennent des unités originales, douze de sources PC adaptées.
Le décompte exclut les échanges, le réseau, les amis et le visualiseur de
développement. Il concerne les fonctions d’entrée, sans compter leurs dépendances.

Les journaux g5 à g128 montrent 11 modes. Douze paires de traces annexes
historiques couvrent les 12 autres, dont boutique, tutoriel et puzzle.
Onze paires de sauvegardes annexes sont identiques. À la création, 14 octets
sur 6 924 diffèrent après décompression, tous dans l’identifiant temporaire
aléatoire et son CRC vérifié par le test. Aucune sauvegarde n’est modifiée.
Ces traces proviennent de plusieurs révisions. Une entrée de scène ne
garantit ni toutes ses options ni la parité visuelle avec la DS.

Pour comparer la file de commandes de l’ultime tournoi, utiliser
`python3 -B "$NATIVE/tests/clear_continue_eur.py" "$ROM" g127/host.bin file --queue`.
Le premier écart de distribution est précédé d’un écart d’ouverture. La
commande 1 apparaît à 6705 sur PC et est observée à 6707 sur DS. La
deuxième étape du message 26 apparaît à 6969 et 6974. La commande 85 avec
message 12 suit trois itérations plus tard sur les deux plateformes. Cinq
valeurs de compteur n’ont pas d’échantillon DS entre 6705 et la première
observation du message 26. Le compteur seul ne suffit pas à prouver la cause.
L’animation de terrain avance dans le dessin, alors que le moteur peut
faire plusieurs mises à jour par dessin. Aucun délai ajouté.

Défaites de campagne sans accélération

Les deux commandes partent des copies g35 et g37, dans le dossier GXS6.
Prévoir deux nouveaux dossiers par essai et plusieurs Go pour la capture DS.
Ajouter `--verify` pour contrôler les résultats existants.

`python3 "$NATIVE/tests/story_losses.py" "$ROM" g35/host.bin titan-ds titan-pc --titan`

`python3 "$NATIVE/tests/story_losses.py" "$ROM" g37/host.bin paradoxe-ds paradoxe-pc`

Les frappes physiques sont relues sur le compteur EUR. Deux échantillons
identiques d’une touche maintenue peuvent partager une itération.
Les deux tests utilisent title-run. Les sauvegardes restent identiques.
Pour Titan, entrée à 7251, Game Over à 20094, logos à 21038, titre à 21525, reprise du chapitre 13/4 à 23329 sur les trois cibles.
Pour les frères Paradoxe, entrée à 10042, retour au dortoir à 24993 sur
DS et 24911 sur PC. Le chapitre 14/3 ramène à la préparation du deck
à 27143 sur DS et 27061 sur PC. Ces contrôles comparent les destinations
et les transitions. Pour Titan, ajouter `--pixels` à la commande avec
`--titan` pour enregistrer les deux sorties RGB555 (environ 9 Gio de plus).
Ajouter aussi `--verify` pour relire les captures existantes. Sur les
949 échantillons DS du mode 36 et les 489 des logos suivants,
les deux écrans concordent sous Linux et
Wine, y compris les compteurs répétés lors du chargement. La parité du
duel lui-même et des images du menu titre reste à établir.

La sélection négative de Duel_RunScene conserve le deck temporaire de
l’éditeur. Les deux joueurs sont pilotés par le jeu dans ce duel.
Sur PC, 43 cartes avant modification, 42 après retrait. Le test différentiel
retire une carte. Un contrôle Linux séparé sous GDB a comparé les 292 octets
du deck personnel aux deux entrées de pc_reset_deck_tune, sans différence.

Événement de nuit du chapitre 3

Après le test de progression ci-dessous, relancer les jours 4 et 5 dans
le dossier GXS6 avec l’oracle de test installé
`python3 "$NATIVE/tests/campaign_night.py" "$ROM" progression/host.bin j4 j5 nuit retour`.
Les six puis sept fins accélérées portent le personnage au niveau 4.
La septième génération de sauvegarde sert ensuite de départ commun à la
DS EUR et à title-run sans accélération. Le coucher au temps 255 déclenche
0x30300. Au compteur 1155, le drapeau de scénario passe à 1 sur DS et le
script démarre côté PC. Entrée en duel à 2040 sur les trois cibles.
Sur les compteurs observés une seule fois dans la chambre, 1339/1342
états concordent et 1324/1342 paires d’écrans sont identiques.
Le dernier rejeu séparé accélère la victoire du scénario. La pile de scènes
ramène le joueur à la chambre et la sauvegarde 8 contient le chapitre 3/4,
niveau 4, 172 XP et 9874 DP. Le combat entier et le retour sur DS restent
à comparer. Utiliser --verify pour relire les sorties existantes.

Progression accélérée du solo (banc isolé)

Construire explicitement depuis native avec les mêmes paramètres Win64 que title-run
`make -f tests/title.mk build/direct/host/campaign-test build/direct/win64/campaign-test.exe`.
Dans le dossier GXS6, utiliser la génération 4 de la victoire naturelle
`python3 "$NATIVE/tests/campaign_progress.py" "$ROM" victoire/host.bin progression`.
Les sauvegardes produites sont réservées au test. Seuls les exécutables dédiés
compilent CAMPAIGN_FIXTURE. Après l’entrée normale en scène 52 et la distribution,
le banc impose zéro LP à l’adversaire pendant une phase libre. Le contrôle de
fin 021b04c8 appelle 021b0388 et doit rendre le résultat 1. Aucun chapitre, XP,
DP ou compteur n’est injecté. Les récompenses dépendent des actions et de la
durée du combat, elles ne prédisent pas celles de cinq duels joués entièrement.

Le parcours de 27600 entrées affronte 2, 69, 69, 2, 69 et vérifie les deux
compteurs de victoires, la rotation des blocs, les CRC et quatre rechargements
avec title-run sans accélération. Jour 4 après sommeil, niveau 2, 112 XP et
2870 DP. Le passage au niveau 2 exerce File_OpenForLanguage (02006b4c) qui
réessaie la ressource anglaise en l’absence de variante locale. Le test
resource-eur vérifie aussi la priorité de la variante locale et le cache.
Aucune comparaison DS de ces cinq résultats accélérés à ce stade.


Effet FLIP pendant le combat du jour 3

Depuis le même dossier GXS6, `python3 "$NATIVE/tests/flip_campaign.py" "$ROM" "$PHARE/host.bin" flip`
rejoue le coucher au niveau 1, la visite de l’Académie et la rencontre 69.
L’oracle EUR donne les compteurs des appuis après le démarrage par les logos.
La seule entrée injectée dans le jeu est le masque des touches. L’exécutable
de test lit les cartes présentes sur le plateau et la main du joueur.
Pour réexaminer les traces, utiliser `--verify flip "$PHARE/host.bin"`.

Le chemin rapide par le titre place le duelliste à 408/184 au lieu de
216/136. La DS manque donc cette rencontre avec ces touches. Après les
logos, les trois exécutions permettent de poser 4507 au compteur 7233.
L’adversaire attaque, la carte quitte le terrain, la cible 4058 est
sélectionnée à 9071 et quitte le terrain à 9179. Sur les 3627 compteurs
de combat observés une seule fois par la DS, 3623 relevés de 23 champs
concordent. La sélection IA est en avance à 6112, 6391 et 9329, la sortie
de 4507 à 8834. La DS ne fournit pas de relevé à 9330. Aucun test pixel
par pixel de ce combat ni de victoire dans cette séquence.

La cible de diagnostic Linux `build/direct/host/plan-inputs` utilise les
mêmes objets et entrées sans présentation vidéo. Elle sert à chercher les
touches. Seul le rejeu avec `title-run` et son rendu normal compte pour
la validation. Les traces du trajet de 9777 itérations concordent entre
le diagnostic, Linux et Wine. La sauvegarde d’entrée reste identique.


Phare du chapitre 3

Depuis le répertoire des ressources GXS6 avec `direct/`, lancer
`python3 "$NATIVE/tests/lighthouse.py" "$ROM" "$COPIE" phare`. La copie
est la deuxième génération après le paiement de 500 DP pour 4012.
Depuis `native`, lancer ensuite

```sh
python3 -B tests/mail_reference.py "$ROM" "$COPIE" "$PHARE/input" "$PHARE/eur" --story
python3 -B tests/lighthouse.py --compare "$COPIE" "$PHARE" "$PHARE/eur"
```

Les déplacements font avancer le temps de 88 à 206. À 4500 le radar
signale le duelliste 4 au phare. Le jeu déclenche CH03_2_0 et avance
à 3/3. Linux et Wine reviennent au dortoir à 5756 comme la DS, écrivent
la même troisième génération et relisent les deux copies. Sur 294 relevés
de carte (mode, étape, heure, lieu, chapitre, partie), seul le premier à
600 diffère. Six octets sur 6924 diffèrent de la DS. À 0x614 le personnage
65 est dans l’ouest sur PC et absent sur DS, le total à 0x904 est de 10
contre 9. Le pointeur temporaire à 0x81c est nul sur PC. Aucune vérification
des pixels sur ce trajet. Le niveau scolaire est encore 1.


Défaite de scénario

La commande 7 est présente dans 16 scripts EUR. La scène 36 réutilise
cinq fonctions C sans changement, dix adaptées aux structures hôtes,
et le lecteur de taille de palette du moteur principal. Les deux tables
de données originales des étapes et des largeurs sont compilées directement.
Le port réunit les six messages en une table typée et utilise les lecteurs
communs de cellules et palettes, les OAM natifs et le rappel VBlank.
Compiler `build/direct/host/over-test` comme pour le deck. Mêmes fichiers
d’entrée. La touche B à 300 est ignorée et la scène se termine à 943.
Avec `skip`, B à 420 donne une sortie à 442. Les variantes `skip 4` et
`skip 5` vérifient les deux autres messages (italien et espagnol).
Dans les quatre cas les logos ramènent au titre après 489 images sous Linux
et Wine. Sortie préparée de l’Académie, sans preuve du déclenchement par
le scénario ni de l’identité graphique ou sonore.


Examen de promotion

Depuis `native`, `make -f tests/title.mk quiz-test ROM="$ROM"` vérifie
les huit fichiers du quiz pour les cinq langues européennes. Le test
parcourt les 261 questions et leurs réponses, calcule la longueur après
substitution des noms puis vérifie la longueur écrite (7469 textes).
Le test de sauvegarde `tests/backup_roundtrip.sh` vérifie séparément
la mémoire des questions et des scores, y compris après reprise sur
une copie plus ancienne.

Le test isolé pose la demande de scénario 9 à la sortie de l’Académie.
Il passe par Scene_LeaveAcademy, l’entrée 29 (mode 44), les dix questions
puis le retour au mode 8 avec mise à jour des deux compteurs.
Sous Linux et Wine, avec A toutes les 12 trames, le résultat est 1/10
à la trame 5135. Sans entrée au deuxième passage, il est 0/10 à 11334.
Le C reconstruit utilise 0xffff comme indice en cas d’expiration. Le
port suit le traitement des marques à l’écran et compte la question
comme non réussie. À vérifier sur DS, ainsi que les images et le
déclenchement naturel dans la campagne.


Mots de passe des cartes

Pour inclure les deux scripts d’affichage du clavier et de la carte dans
un nouveau fichier de données privé, lancer depuis `native` la commande
`python3 -B script_pack.py "$ROM" --password build/essai/pc-scripts.bin`
après création de `build/essai`. Ce format GXS5 ajoute sept parties aux
scripts GXS4. Le lecteur accepte toujours les formats GXS2 à GXS4.
Depuis `native`, après la préparation des ressources, utiliser
`make -f tests/title.mk password-test ROM="$ROM"` avec les mêmes
variables de compilation que pour `deck-test`. Ce test en mémoire
n’ouvre aucune sauvegarde. Il contrôle le clavier, les tables EUR de
codes et de prix, la disponibilité, les remises de l’esprit 13 et le
dialogue d’achat (refus, annulation, débit, carte et titres).
Le parcours complet passe par Continuer et l’Académie. Dans un nouveau
répertoire build/essai, préparer aussi direct, sfx.bin et duel-records.bin.
Utiliser un chemin ROM absolu et une sauvegarde de test du jour 2 après
le premier duel (513 DP). Depuis ce répertoire, lancer

```sh
python3 -B ../../tests/password_campaign.py "$ROM" ../t764/host.bin achat
python3 -B ../../tests/password_campaign.py save "$ROM" ../t764/host.bin persistance
cd ../..
python3 -B tests/mail_reference.py "$ROM" build/t764/host.bin build/essai/achat/input build/essai/eur --password
python3 -B tests/mail_reference.py "$ROM" build/t764/host.bin build/essai/persistance/input build/essai/eur-save --password-save
cd build/essai
python3 -B ../../tests/password_campaign.py compare achat eur
python3 -B ../../tests/password_campaign.py compare-save ../t764/host.bin persistance eur-save
```

Linux et Wine débitent 500 DP à l’image 6577 comme la DS et relisent
la troisième carte 4012 après sauvegarde au dortoir. Comparaison EUR
en fin d’itération sur 1097 images du mode 32, dont 1073 états et 156
paires d’écrans identiques. Le premier écart apparaît dès 5752.
Sur 6924 octets décompressés, 34 diffèrent dont 28 dans les raretés
des boosters. Le passage aux crédits par mot de passe nécessite GXS6.
La branche du mot de passe spécial reste à tester.

Générique et sauvegarde de fin

Depuis `native`, utiliser une ROM EUR locale, un fichier de test après
le premier duel et un nouveau dossier dans build. Les scripts GXS6
ajoutent les 25 parties du jeu de paires et les deux du défilement.
Les 206 lignes, les 160 références de textes et les formats sont lus
ou vérifiés dans la ROM à l’exécution. Aucun code C n’est généré.

```sh
rom=$(realpath "$ROM")
mkdir build/fin
python3 -B script_pack.py "$rom" --credits build/fin/pc-scripts.bin
make -f tests/title.mk build/direct/host/credits-test build/direct/win64/credits-test.exe
cd build
direct/host/credits-test "$rom" fin/pc-scripts.bin t764/host.bin fin/linux.bin
wine direct/win64/credits-test.exe "Z:$rom" fin/pc-scripts.bin t764/host.bin fin/win.bin
cmp fin/linux.bin fin/win.bin
direct/host/credits-test read fin/win.bin
wine direct/win64/credits-test.exe read fin/linux.bin
direct/host/credits-test "$rom" fin/pc-scripts.bin t764/host.bin fin/non.bin cancel
cmp t764/host.bin fin/non.bin
```

Le test prépare la pile carte et Académie et la demande de scénario 8.
La sortie de l’Académie, le jeu de paires par entrées tactiles, la fin
du générique et le dialogue de sauvegarde utilisent les fonctions du jeu.
Les 34 fonctions du générique se répartissent entre 23 fichiers originaux
compilés directement et 11 adaptés dans pc/credits. Les changements
concernent les pointeurs, les registres, les scripts, les appels de scène
et les paramètres inutilisés. Les banques A+D utilisent les mêmes deux
emplacements logiques que A+B. Les transferts ne doivent pas modifier
les banques des autres moteurs.

Le test vérifie le titre 33, les messages 116 et 119, l’indicateur de fin,
le retour au gestionnaire du titre après les logos et la relecture.
Les captures sont échantillonnées pour tester le rendu. Le départ depuis
le chapitre final réel et la parité DS des deux écrans restent à vérifier.

Liaison de l'éditeur et audit hors compilation

`deck-test` lie explicitement toutes les unités de `deck_menu` avec
les objets du jeu. L'essai vérifie notamment la sélection de la recette
49, son adresse complète dans la demande de dialogue, le refus d'un
deck vide, les filtres restaurés et les marques. Il n'ouvre aucune
connexion. Pour contrôler les types avec l'outil de `tests/ast/check.sh`,
utiliser depuis `native` le binaire `inventory` recompilé et une liste
de chemins C, un par ligne. Le mode `--deck` applique les en-têtes PC
et ajoute le type canonique de chaque appel direct au relevé TSV.

```sh
llvm=/usr/lib64/rocm/llvm
LD_LIBRARY_PATH="$llvm/lib" C_INCLUDE_PATH="$("$llvm/bin/clang" -print-resource-dir)/include" \
  build/ast-review/inventory --deck < build/deck-units > build/deck-audit.tsv
```

Le premier lot contient 38 fonctions dont 26 inchangées et cinq unités
de données. Les 11 paramètres inutilisés et le pointeur de recette
transporté par un entier expliquent les 12 écarts de compilation avec
les mêmes en-têtes PC. Les 28 appels internes vers 15 fournisseurs ont
des signatures concordantes. Ces chiffres ne mesurent pas le rendu.

Les tests isolés exercent les trois types de duel, le titre de manche
(114 mises à jour quand il apparaît), le début (104) et les quatre
résultats (138 chacun). Ils contrôlent les demandes de son sans lecture
audio. Ils comparent les tuiles et palettes des indicateurs de page sur
les deux moteurs, initialisent les matrices et vérifient la réutilisation
des 112 objets de carte et la libération des six canaux. Le passage complet
à la vue 3D dépend encore des gestionnaires de scripts.

Le paquet GXS2 ajoute 48 octets de données d’éclairage. Régénérer le
paquet privé avec la commande ci-dessus pour remplacer la première version.
L’interpréteur atteint la commande 0x42 après 35 mises à jour dans le
test de temporisation. Trois scripts EUR (24, 68, 70) exercent la luminosité.
Les tests de déplacement partagent le même code entre les cartes et les
deux moteurs d’écran. Ils vérifient aussi les fenêtres et les mélanges.
La file de textures passe 130 cycles de chargement et libération.
Les contrôles du dessin 3D portent sur les rappels et les matrices de la
hiérarchie des objets. Le rendu des pixels reste à vérifier.

À cbfc23263, les tables de commandes et de gestion des objets exposent
les dépendances individuelles de chaque gestionnaire. Cette mesure plus
fine explique la hausse du nombre de symboles manquants.
À 5a8093b36 la liaison de 0229a98c manque de 55 fournisseurs sur les deux
cibles. Depuis 7ded957a8, 159 des 186 absences initiales ont disparu et
28 nouvelles sont apparues. La compilation directe produit pc-check.exe,
un exécutable de tests. Le jeu complet et le premier tour jouable restent
à valider. Les sept séquences visuelles exactes sur chaque cible datent du
parcours mixte de a33c25e6d, qui s’arrête avant la boucle de duel.


### Caméra et modèles

Les deux premières matrices de vue du script 0 correspondent aux 12
mots des images 44 048 et 44 049 de la capture indépendante conservée
dans build/models-oracle.log. Pour relire les mesures avec une ROM
privée et la configuration de test de COMPARAISON.md, utiliser

```sh
python3 -Bu tests/meet_route.py "$ROM" --models >build/models-new.log
grep -E '^view [0-9]+ [12] ' build/models-new.log
```

Le test direct ouvre la caméra avec 02023274, exécute le début du script
et compare les matrices. Il ne reproduit ni le compteur de départ du jeu
ni ses pixels. Les tests de mémoire couvrent les cinq zones de textures,
les palettes et la libération différée. Les gestionnaires de mémoire
de la caméra utilisent les mêmes objets que les tests gfd et g3.

L’inventaire indépendant archive-check.txt contient les tailles et CRC
des 918 fichiers de 362 archives. Si RESOURCE_DIR change, placer ce fichier
dans le même répertoire que sfx.bin. Le test décode et libère
362 modèles, puis vérifie les quatre lecteurs d’animations sur 261 YICA,
74 YITA et 189 et 32 fichiers des deux variantes YIMA. Chaque animation
passe une mise à jour Object3d_Update. Le test ne démontre pas encore
le chargement par la commande 0x42 au sein du duel.

### Géométrie et durée de vie des archives

Depuis d1f9c47d4, les cibles test-resources et test-resources-windows
exercent le dessin des cartes de type 3. Le lecteur indépendant se lance
depuis native avec la même ROM privée.

    python3 -B tests/model_lists.py ../../../orig/baserom_eur.nds

Le flux statique comporte 2 548 listes, 3 733 188 octets et un CRC32
de 32f73fea. Les commandes 0x40 et 0x41 passent par les 17 configurations
de formes, avec 92 sommets et cinq chemins de texture. Le test distingue
les demandes en attente et le rappel de fin. Pour 0x42 et 0x43, 295
entrées chargent leur modèle et les lectures produisent 2 434 listes
animées. Le modèle conserve l’archive tant que les pistes y accèdent,
y compris pendant les mises à jour précédant sa destruction.

Trois fichiers card00, card01 et card02 sont absents du dossier effect
de la ROM EUR. L’archive e0009_back ne contient pas toutes les animations
déclarées. Le test vérifie ces échecs. La sortie de géométrie alimente
un collecteur de test. La rasterisation et la fidélité des images du duel
restent à établir. À ce jalon les deux éditeurs de liens atteignent
2 721 objets et signalent 54 symboles manquants pour 0229a98c.


### Ouverture du duel et plateau

Les deux scripts initiaux exécutent 67 et 12 éléments avec les entrées
de l’état EUR enregistré à 44039. Pour vérifier les deux premiers états
dans un test isolé, utiliser la commande suivante après préparation.
Le premier appel requiert l’oracle externe de test et une ROM privée.

```sh
python3 -B tests/meet_route.py "$ROM" --models --script-inputs >build/reference.log 2>&1
GX_MODEL_TRACE=1 make -f pc.mk RESOURCE_DIR=build test-resources >build/opening-host.log 2>&1
GX_MODEL_TRACE=1 make -f pc.mk RESOURCE_DIR=build test-resources-windows >build/opening-wine.log 2>&1
python3 -B tests/compare_models.py --opening build/reference.log build/opening-host.log build/opening-wine.log
```

Chaque état compare les 12 composantes de la vue enregistrée et
18 champs de chacun des 12 objets. Seul le passage de quatre transferts
sur neuf entre ces mises à jour reproduit les 228 valeurs du second
état. Cette mesure ne règle pas la cadence du jeu.

Le test couvre aussi 717 modèles supplémentaires, les 49 entrées de
terrain, les marques de fusion et de sacrifice, les palettes du curseur
et les flèches des deux joueurs. Il lit la mémoire des sprites et des
fonds. Une attaque en partie reste à vérifier.

À efc8c8fca, la liaison directe de 0229a98c atteint 2 794 objets.
Les 12 symboles manquants concernent l’affichage du duel (6), les scripts
(2), le son (3) et G3_SwapBuffers. Le PE pc-check.exe exécute des tests.
Le point d’entrée du jeu complet reste à relier.

Les cibles test-resources et test-resources-windows contrôlent les
1 460 notices françaises (384 deuxièmes pages et 52 pages suivantes).
Elles déclenchent la pagination directement. Elles vérifient aussi les
noms japonais, les compteurs de tour et les six modes de secousse des
points de vie. Le test de la lettre A compare 65 536 pixels décodés
séparément à partir de la ROM. Le fichier fw_r1616l.bin est absent de
cette édition EUR.

Le test de gros plan utilise les objets 46 à 48 du script d’ouverture.
Il compare les commandes GX de trois quadrilatères et neuf cas masqués.
Les tests des huit fonds utilisent des objets isolés et contrôlent les
priorités, le défilement, les fondus et la libération des mouvements.
La comparaison des deux états de 228 champs reste distincte du contrôle
des pixels. Le rendu 3D complet, le son et le premier tour par les
entrées normales restent à valider.

### Fenêtres et listes de duel

Les commandes 49 et 50 utilisent le même propriétaire de fenêtre que
le dessin et le contrôle tactile. Les textes GAME emploient soit deux
lectures du fichier, soit les tables chargées dans DuelCardTables.
Les tests de ressources comparent cinq libellés et les tuiles du bilan
entre ces deux chemins. Ils couvrent les 14 autres modes de fenêtre,
le refus d’une réponse, les récompenses, six listes, huit tris stables,
16 défilements et le seuil de six cartes. Un observateur vérifie les
demandes de changement de vue à la fermeture en test isolé.

Les tests vérifient les attributs de 48 sprites simples sur les deux
écrans, en 16 et 256 couleurs. Ils contrôlent la mise en file de deux
chargements et appellent leurs rappels séparément. Le transfert en jeu
et les sprites animés restent à vérifier.

À efc8c8fca, la cible test-request-dispatch attend Sound_PlayEffect,
Sound_PlayMusic, func_0202884c et func_02029204. Les deux derniers
pilotent la mise à jour et le dessin des sprites de script. L’audit
élargi aux tables d’effets compte encore 103 dépendances sans fournisseur.
La dernière comparaison des sept séquences complètes date de a33c25e6d
sur le parcours mixte. Les tests directs comparent séparément les deux
instantanés de l’ouverture à la référence EUR.

## Boucle 0229a98c au jalon f566dd340

Les deux cibles suivantes utilisent les mêmes archives que les tests EUR.

```sh
make -f pc.mk test-request-dispatch
make -f pc.mk WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar" test-request-dispatch-windows
```

Depuis 7ded957a8, le nombre d’objets atteints depuis la boucle passe de
681 à 2 859. La commande `python3 -B tests/link_frame.py` utilise les
deux archives et un main de test pour le démarrage standard du runtime.
La référence volatile force la liaison de la boucle sans l'appeler.
Sur les deux cibles, les 186 symboles manquants sont résolus. Cette
mesure exclut les branches indirectes sans référence statique et les
initialisations 0229a19c et 0229a7e8. Le PE pc-check.exe est un
programme de test. La branche directe ne lance pas encore le jeu.

Les tables 022cad34 et 022c9ad0 disposent de leurs 234 et 104 fournisseurs
dans l’archive. La couverture des symboles ne garantit ni la compatibilité
des structures ni l’exécution des effets. Les modules suivants ont été
exercés sous Linux et Wine avec les ressources EUR privées.

* Le lecteur de scripts commun traite les sept types. Les types 4 et 5
  sont couverts par des cas isolés, absents du corpus des 81 scripts.
  Le curseur animé parcourt 192 mises à jour sur deux moteurs.
  Les deux instantanés de 228 champs correspondent à la référence après
  quatre transferts sur neuf. Les entrées d’ouverture sont en partie
  capturées. La chronologie réelle et les pixels restent à contrôler.
* Le gestionnaire des voix utilise les 205 entrées de ds_data_hed.sdat.
  Le test observe les appels au pilote, les répétitions, les échecs de
  chargement, les fondus et les pistes différées. Le pilote de lecture
  reste à intégrer. Une demande sans pilote initialisé arrête le programme.
  La valeur de retour entière identifie une voix par son indice plus un.
* Le clavier partage le curseur des commandes tactiles et la table EUR
  de déplacements. Les tests parcourent les deux mains, les passages
  entre joueurs, les mains vides et les 49 terrains dans les quatre
  dispositions. Le test de rotation compare les lignes du fond entre
  dispositions. Il ne fournit pas de référence indépendante des pixels.
* Les contrôles utilisent les onze fichiers de boutons, neuf pas de zoom
  et le cache de libellés. Le dessin des résultats lit la sauvegarde
  et les tables de niveaux pour trois modes de liaison et seize partenaires
  ou aucun. Le bandeau d’état traite les 1 460 noms français, huit
  défilements et huit libellés de piles. Le code de 022ab3e4 conserve
  ses branches et sépare le break final pour lever le diagnostic GCC.

Les sept séquences de référence du parcours mixte restent datées de
a33c25e6d. Aucune nouvelle exécution de ce parcours avec transformation
de sources au build. Le premier tour jouable et l’attaque par les entrées
du jeu restent à établir.

### Menus, messages et scripts des effets

Depuis le changement ee248df95, régénérer le fichier de données local
avec la commande suivante avant de lancer test-resources et
test-resources-windows.

```sh
python3 -B script_pack.py "$ROM"
```

Les scripts passent parfois au bloc suivant sans saut. Les seules
relocalisations laissaient 92 intervalles absents. Le sixième élément
d'une liste menait ainsi à un mot nul au lieu du test à 020d4080.
La préparation vérifie maintenant chaque octet entre 020ce438 inclus et
020e0e70 exclu dans l'image EUR décompressée. La même vérification sur
le second script du plateau, de 020e5cc8 à 020e65ac exclu, restaure
240 octets et 18 références dont la suite à 020e5ebc. Le CRC du paquet
est c5daf689. Le test des effets de combat vérifie aussi 54 références.

Les essais isolés chargent les tables de cartes et les deux scripts du
plateau. Les modes 3 à 11, 13, 14, 16, 18 à 20 et 22 à 25 attendent la
fermeture demandée par les scripts. Les transferts sont vidés entre
mises à jour. Les listes de cinq et six cartes se terminent après 243
et 288 mises à jour. Le second cas réutilise trois chemins de textures.
Ces durées mesurées sous Linux et Wine restent à comparer à la DS.

Le test du menu 022a215c parcourt les deux réponses au clavier et
le décompte des récompenses avec un résultat imposé dans le test.
Il atteint 19 lignes et 773 DP. Pour les lignes de continuation, le jeu EUR
lit un indice non signé à 022a2260. Avec le bit 0x8000, la mise à jour
sort de la sauvegarde et atteint le tampon audio. Le port marque uniquement
les lignes principales. Cet écart volontaire évite une écriture hors limites.

### Plateau et affichage de l'attaque

Les deux tests de ressources exécutent 022b595c et l'ouverture 26
pendant 152 cycles, puis deux requêtes 12. Les cartes, les positions
et la perte de 500 points proviennent du test. La sélection du modèle
4007 est confirmée par le script aux cycles 4 et 9. Les dégâts sont
affichés au cycle 88 et les séquences se terminent aux cycles 182 et
212. Les variantes isolées conservent le contrôle du modèle incorrect
pendant 18 cycles. Elles terminent 12 cycles plus tôt après déblocage.
Les 614 lignes de modèles donnent 117 888 appels de contrôle et
16 160 déplacements. Les 28 voix logiques utilisent un pilote de test
sans sortie audio.

Appeler pc_geometry_begin avant les soumissions 3D et pc_geometry_release
à la fermeture. G3_SwapBuffers publie une image de commandes avec les
matrices, les matériaux, le tri et la profondeur. Les listes restent
valides jusqu'à l'échange suivant. Les essais comptent 16 719 listes
sur 546 échanges. Les pixels 3D restent à produire. Aucun de ces
résultats ne valide encore une attaque jouée au clavier.

### Mélange initial

Avec les captures privées et les ressources préparées, lancer

```sh
make -f pc.mk WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar" test-shuffle
```

SHUFFLE_LOG indique le journal DS (build/queue-eur.log) et SHUFFLE_SETUP
l’état initial natif (build/replay/native/build/duel-start.bin). Le test
compare les 9 692 octets Linux et Wine, puis les champs et empreintes DS.
Le compteur naturel de la capture vaut 43 592 au lieu de 43 557. La cible
échoue sur le générateur et les deux paquets. Le contrôle isolé à compteur
égal réussit. Ses données restent dans OUT et ne modifient pas le jeu.

### Entrée et attaque depuis la capture privée du premier duel

À 49b678b51, régénérer les données de modèles avec la ROM EUR.
La table contient 614 enregistrements de 44 octets. Le symbole interne
020f18f4 ne termine pas la table. Depuis native avec ZIG en chemin absolu,
les données de test habituelles et le fichier SHUFFLE_SETUP du mélange,

```sh
python3 -B script_pack.py ../../../orig/baserom_eur.nds
make -f pc.mk WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar" test-entry test-entry-windows
GX_DELAY_DRAW=1 make -f pc.mk test-entry
```

Le test recharge 556 octets à partir du générateur et un mot de sauvegarde.
Le champ unkb84 vaut 21 d’après la trace EUR. Les autres champs absents
restent à leur valeur initiale. Les deux initialisations 0229a19c et
0229a7e8 précèdent 3 200 appels à 0229a98c. Le banc fournit uniquement
les boutons après le démarrage. Le jeu choisit les actions adverses.

| Observation | Linux et Wine | Linux avec décalage |
|---|---:|---:|
| Sixième carte | 354 | 371 |
| Invocation 4915 | 584 | 601 |
| Carte adverse 4060 | 1501 | 1518 |
| Retour au joueur | 1695 | 1712 |
| Sélection de cible | 2500 | 2517 |
| Étape de combat 7 | 2715 | 2732 |
| Reprise du choix | 2960 | 2977 |

Les deux monstres restent sur le terrain et chaque joueur garde 8 000 PV.
Le test vide les transferts en attente à chaque image, observe le son et
conserve les listes 3D. La cadence des transferts, les pixels et le son
restent à vérifier. Le test ne démarre pas au titre et ne lit pas le clavier.

## Comparaison des écrans à l’ouverture du duel

Depuis native, après préparation des ressources et de host.gxh, utiliser
le banc de référence externe de door_reference avec la ROM EUR privée.
Le répertoire de capture, les traces et les images restent sous build.

```sh
make -f pc.mk build/direct/host/resource-eur
python3 -B tests/duel_pixels.py "$ROM" build/eur-pixels-127
(cd build && direct/host/resource-eur "$ROM" duel-records.bin pc-scripts.bin host.gxh host.raw)
python3 -B tests/compare_opening.py build/eur-pixels-127 build/host.raw
```

Pour isoler le décalage de graine, la commande suivante utilise uniquement
les données issues de la DS et sa trace privée correspondante. Refaire les
deux dernières commandes avec eur.gxh et eur.raw pour ce test isolé.

```sh
python3 -B tests/pack_handoff.py build/eur-pixels-127/eur-entry.bin build/boot-oracle.log build/eur.gxh
```

À 3812551a8, 320 images natives sans entrée et 341 images EUR partagent
308 valeurs du compteur de script. Le comparateur conserve toutes les
répétitions. Sur 318 paires, les deux tailles de main concordent toujours.
Avec le compteur natif 43592, 2 écrans du haut et 59 du bas correspondent
pixel par pixel. Avec 43557 en test isolé, les comptes sont 2 et 79.
La première différence observable arrive au compteur 6 (image EUR 44050).
La référence ne couvre pas 3 à 5. À 300, le placement et la luminosité des
cartes en main restent incorrects. Les tailles de main ne suffisent pas
à vérifier les identifiants des cartes ou l’état complet du moteur.

### Duel direct, sortie et paquets EUR

Depuis native, utiliser un chemin absolu vers la ROM EUR pour ROM.
Le fichier privé host.gxh provient du passage après pierre-feuille-ciseaux.
La préparation ne contient aucun code du jeu. Avec MinGW et Wine ou
les variables WINCC et WINAR définies pour Zig comme indiqué plus haut :

```sh
export RESOURCE_DIR=build SHUFFLE_SETUP=build/host.gxh
python3 -B tests/prepare_duel.py "$ROM"
make -j3 -f pc.mk duel-windows test test-windows
for target in test-resources test-resources-windows; do
    GX_TEST_DECKS=deck-output.bin make -f pc.mk "$target" &&
    python3 -B tests/compare_decks.py "$ROM" build/deck-output.bin || exit 1
done
for choice in 1 second cancel; do
    GX_TEST_RECRUIT="$choice" make -f pc.mk test-entry test-entry-windows || exit 1
done
for mode in 1 hold; do
    GX_TEST_DEFEAT="$mode" make -f pc.mk test-entry test-entry-windows || exit 1
done
(cd build && wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin host.gxh)
```

La boucle de prévisualisation 020ce390 à 020ce420 ajoute 80 octets
et quatre références au paquet. Relancer la préparation après mise à jour.
Les tests comparent les 144 lignes à la table ARM9 et les 141 paquets
aux fichiers YDC. Les lignes 56, 99 et 105 désignent deck/011.ydc,
absent sur EUR. Deck_Load renvoie zéro sans modifier la destination.
Ce contrôle ne remplace pas encore le passage privé des deux paquets.

Rat Géant peut recruter 4358, choisir 4522 ou renoncer. En renonçant
puis en passant, le joueur perd au douzième tour. Le mode hold maintient
la musique 43 pour vérifier que la scène attend. Sans sortie sonore,
0229ab6c termine le fondu, restitue les 556 octets et avance le temps.
Le test clavier de la fenêtre sous Wine avec 52 appuis a terminé le duel
à 15130 puis quitté à 15146. Le retour à la campagne reste à raccorder.

À la reprise du fichier postérieur au pierre-feuille-ciseaux, le chargeur
rétablit l’étape 2 de Duel_RunScene, absente du fichier. La demande locale
passe à l’étape 3 et appelle le gestionnaire d’overlay typé. Après le fondu,
pc_end_duel comptabilise le résultat une seule fois en mémoire, puis
s’arrête avant Scene_ReturnToPrevious. Le compteur utilisé pour la prochaine
graine reste local à l’exécution autonome. Le fichier de reprise ne contient
ni pile des scènes ni compteur global au retour du pierre-feuille-ciseaux.
Aucune sauvegarde sur disque n’est modifiée.

### Reprise locale avec paquet adverse lu en jeu

Depuis native avec ROM en chemin absolu, RESOURCE_DIR=build et les
fichiers privés déjà préparés :

```sh
python3 -B tests/local_handoff.py build/host.gxh build/local.gxh
export SHUFFLE_SETUP=build/local.gxh
GX_EXPECT_SETUP=host.gxh GX_TEST_DEFEAT=1 make -f pc.mk test-entry test-entry-windows
GX_TEST_DEFEAT=1 make -f pc.mk test-window-keys
(cd build && wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin local.gxh)
```

Le fichier privé GXH2 (328 octets) conserve le paquet du joueur, les
contrôles, le premier joueur, la langue, la graine et les identifiants.
Le jeu charge le paquet adverse depuis la ROM et lit son niveau et son
nom. Seul le test utilise host.gxh pour vérifier les 556 octets obtenus.
Les deux reprises ont donné les mêmes 320 images initiales par écran sur
Linux et Wine aux deux compteurs. La progression avant le duel et
l’inventaire du joueur restent à intégrer.

### Présentation et horloges du duel

La fenêtre lit les deux écrans visibles. Un dessin prépare l’autre paire,
que pc_vblank publie ensemble au prochain rafraîchissement. L’image
précédente reste visible tant que le dessin suivant n’est pas prêt. Les
tests couvrent aussi l’inversion des écrans et deux interruptions sans
nouveau dessin. La boucle autonome fournit une interruption par dessin.

Pour diagnostiquer le rattrapage de Main_RunLoop en test uniquement,
préparer paired.gxh avec tests/local_handoff.py depuis eur.gxh. La
capture externe produit timing.txt avec le numéro d’image, le compteur
du script, les VBlank en attente, extraFrames, le compteur global, le
temps joué et le compteur local. Seul le temps joué détermine le nombre
d’interruptions envoyées par le banc, vérifié contre extraFrames. Les
images DS ne sont lues que par le comparateur après exécution.

```sh
python3 -B tests/duel_pixels.py "$ROM" build/eur-pixels-185
python3 -B tests/local_handoff.py build/eur.gxh build/paired.gxh
(cd build && GX_TEST_TIMING=eur-pixels-185/timing.txt direct/host/resource-eur "$ROM" duel-records.bin pc-scripts.bin paired.gxh timed.raw)
python3 -B tests/compare_opening.py build/eur-pixels-185 build/timed.raw --timing
```

Les captures Linux et Wine sont identiques pour les trois essais.
Sur 318 paires à cadence native, les comptes exacts haut/bas passent
de 2/59 à 2/61 avec la graine native et de 2/79 à 2/147 avec la graine
EUR. Avec les deux paramètres EUR, le banc observe 319 dessins pour
334 mises à jour. Sur 323 paires les comptes passent de 1/94 à 16/227.
Les compteurs 9 à 23 correspondent sur les deux écrans dans cet essai.
Le premier écart subsiste à 6, avec 4 449 pixels en haut. La position des
cartes et le rythme des transferts ne sont pas encore fidèles.

Le rasteriseur calcule la couverture sur une grille de 1/16 de pixel,
échantillonne les positions entières et arrondit la composante de couleur
interpolée. Le test raster_grid.inc utilise un quadrilatère indépendant,
neuf décalages et un dégradé rouge. Sur le haut des deux séries précédentes
à cadence native, le total de pixels différents descend de 10 370 696
à 8 622 072 (graine native) et de 10 034 207 à 7 916 777 (graine EUR).
Avec les deux paramètres EUR, il descend de 8 661 773 à 6 262 904.
Les totaux du bas restent inchangés. Les cartes en main posent encore
problème, notamment au compteur 300.

Comparaison indépendante du deuxième combat
--------------------------------------------

Avec les variables GXM1 ci-dessus encore définies, lancer depuis native
vers un nouveau répertoire privé. La trace soumet chaque affichage.

```sh
python3 -B tests/dice_reference.py "$ROM" build/dice-ref
export GX_CONTINUE_KEYS=../tests/map-dice.txt
GX_BOARD_TRACE=h make -f pc.mk test-entry >build/host.log 2>&1
GX_BOARD_TRACE=w make -f pc.mk test-entry-windows >build/win.log 2>&1
python3 -B tests/compare_dice.py build/dice-ref build/host.log build/win.log build/h build/w
unset GX_CONTINUE_KEYS
```

Les 9 600 états et les onze paires d’images échantillonnées concordent
entre Linux et Wine. Sur 9 346 compteurs également observés sur EUR,
9 298 ont les mêmes douze champs de duel. Première différence de phase
à 248. La valeur 5 apparaît à 8 415 sur PC, à 8 416 sur EUR. Demande,
fin du lancer, dégâts et reprise concordent à 8 414, 8 689, 9 035 et
9 123. Les échantillons ont huit écrans inférieurs exacts et aucun
supérieur exact.

Le passage de Duel_RunScene aux deux initialisations conserve maintenant
une fin de boucle par appel, avec la file de chargement, le VBlank et
la mise à jour des compteurs. La première mise à jour du plateau
commence à 44 109. L’horloge concorde sur 9 016 compteurs et accuse
un retard d’une unité sur 330. Les treize champs concordent sur 8 968
compteurs contre zéro avant cette correction.
Le comparateur garde la première observation physique de chaque
compteur. Sur 38 compteurs, au moins une valeur de jeu change avant
l’incrément suivant. À 248, la phase vaut 7 à l’image DS 44 293,
puis 0 à 44 294. Le PC observe 0 en sortie de mise à jour.

Effets au retournement
----------------------

Les tests test-resources et test-resources-windows appellent directement
Ov002_TriggerAfterDamageEffects à l’étape 1 et func_ov002_02277e4c
à l’étape 9, dans les deux camps. Après les dégâts, 4507 et 4568
déclenchent la commande 0x61 puis un événement 21. Pour 5418,
Card_GetFlipKind renvoie zéro et aucun événement n’est inséré.
Le gestionnaire d’invocation Flip reconnaît 5418 dans sa propre liste
et crée un événement 7, également observé pour 4507. Le filtre de
5418 refuse le monstre allié et accepte le monstre adverse.
Ces tests isolent les conditions d’entrée et le ciblage. Ils ne
mesurent ni le rendu ni la résolution finale du maillon.

Troisième attaque et défausse
-----------------------------

Le parcours étendu conserve toutes les entrées et les contrôles du
deuxième combat. Depuis native avec les mêmes variables GXM1, utiliser
un dossier de référence neuf. Le dernier zéro de chaque fichier indique
la fin de sa mesure.

```sh
python3 -B tests/dice_reference.py "$ROM" build/third-ref --third
export GX_CONTINUE_KEYS=../tests/map-dice.txt GX_AFTER_DICE=../tests/map-third.txt
GX_BOARD_TRACE=h3 make -f pc.mk test-entry >build/host3.log 2>&1
GX_BOARD_TRACE=w3 make -f pc.mk test-entry-windows >build/win3.log 2>&1
python3 -B tests/compare_dice.py build/third-ref build/host3.log build/win3.log build/h3 build/w3 --third
unset GX_CONTINUE_KEYS GX_AFTER_DICE
```

Le test appelle le moteur avec les touches du joueur. Sur les deux
cibles et dans la capture EUR, la cible 4060 est enregistrée à 12 301,
la sélection de défausse commence à 13 608 et la carte 4346 fait
passer les PV adverses de 7 200 à 7 800 à 14 337. Le joueur reprend
la main au tour d’indice 10. À 15 000, il a six cartes et 8 000 PV.
Sur 14 614 compteurs communs, les douze champs de jeu concordent
14 540 fois et les treize champs avec horloge 14 027 fois. Sur les
17 paires d’images, 13 écrans inférieurs sont exacts, aucun supérieur.
Le test externe par messages clavier Win32 s’arrête au parcours
précédent. Cette extension utilise le point d’entrée de test C.

Retour sur la carte après une défaite
-------------------------------------

Seul le départ GXM1 charge une carte complète. Après le fondu,
Duel_RunScene comptabilise la défaite puis Scene_ReturnToPrevious
dépile le mode 4 et rappelle Ov011_RunMapScene. Le test vérifie les
556 octets, le bilan du joueur, la pile et 120 mises à jour de la carte
avec rendu. L’application Win32 utilise la même reprise. La vérification
ci-dessous passe par le contrôleur C sous Linux et Wine. La sauvegarde
reste en mémoire.

Depuis native avec les variables GXM1, lancer ces trois essais.
La seconde séquence retarde uniquement la touche B de 40 000 à 40 005.
Les traces détaillées des deux cibles doivent rester séparées dans le
journal grâce à la synchronisation de sortie de GNU Make.

```sh
export GX_CONTINUE_KEYS=../tests/map-dice.txt GX_AFTER_DICE=../tests/map-third.txt
export GX_FLIP_KEYS=../tests/map-flip.txt GX_MAP_RESULT=../tests/map-result.txt
export GX_RESULT_TRACE=1
for k in 0 1 2; do
    option=--result
    late=0
    held=0
    if test "$k" = 1; then option=--late; late=1; fi
    if test "$k" = 2; then option=--held; held=1; fi
    python3 -B tests/dice_reference.py "$ROM" "build/ref-$k" "$option" || exit 1
    GX_RESULT_LATE=$late GX_RESULT_HELD=$held make -j3 --output-sync=target -f pc.mk test-entry test-entry-windows >"build/match-$k.log" 2>&1 || exit 1
    python3 -B tests/compare_result.py "build/ref-$k" "build/match-$k.log" || exit 1
done
unset GX_CONTINUE_KEYS GX_AFTER_DICE GX_FLIP_KEYS GX_MAP_RESULT GX_RESULT_TRACE
```

Les trois variantes sur PC terminent le duel au compteur 46 029,
avec 0 et 8 400 PV. La première séquence sur DS reste au tour
d’indice 28 avec 700 PV. Le compteur 40 000 présente deux états
successifs sur DS. À 40 623, le PC passe au tour 27 avant la DS.
Le comparateur affiche les divergences et vérifie l’identité Linux/Wine
et les touches, sans exiger une parité DS encore absente.

Les observations en fin d’image montrent que les impulsions brèves
peuvent manquer dans la mémoire des touches de la DS. À 40 000, B
est présent. Les deux appuis sur Droite à 40 060 et 40 120 sont absents.
Dans le deuxième essai, B manque à 40 005 et les deux directions
sont présentes. Une lecture en fin d’image peut manquer un état
transitoire du moteur.

Le troisième essai maintient chaque touche trois images physiques sur DS
et trois mises à jour sur PC à partir de map-result.txt. Les instants
d’envoi initiaux restent inchangés. La défaite intervient à 46 029
sur les deux plateformes. Sur 15 708 compteurs communs, 15 632 concordent
pour les sept champs observés. Le comparateur vérifie dix valeurs à six
instants de l’horloge, dont le passage du mode 52 au mode 4 à 90 154,
la profondeur de pile 2 puis 1 et la nouvelle graine 24 618.

Pour les images, partir des variables GXM1. Utiliser la capture
--held contenant return.npz et des journaux séparés.

```sh
export GX_CONTINUE_KEYS=../tests/map-dice.txt GX_AFTER_DICE=../tests/map-third.txt
export GX_FLIP_KEYS=../tests/map-flip.txt GX_MAP_RESULT=../tests/map-result.txt GX_RESULT_TRACE=1
export GX_RESULT_HELD=1 GX_RESULT_LATE=0
GX_RETURN_SCREENS=return-host.raw make -f pc.mk test-entry >build/return-host.log 2>&1
GX_RETURN_SCREENS=return-win.raw make -f pc.mk test-entry-windows >build/return-win.log 2>&1
cat build/return-host.log build/return-win.log >build/return-both.log
python3 -B tests/compare_result.py build/ref-2 build/return-both.log build/return-host.raw build/return-win.raw
unset GX_RESULT_HELD GX_RESULT_LATE
unset GX_CONTINUE_KEYS GX_AFTER_DICE GX_FLIP_KEYS GX_MAP_RESULT GX_RESULT_TRACE
```

Le test réactive le rendu à partir de la confirmation finale, pendant
le fondu et le retour. Il conserve le premier affichage DS par compteur,
de 90 155 à 90 274. Linux et Wine produisent les mêmes pixels. Sur DS,
113 écrans supérieurs et 118 inférieurs concordent, soit 112 paires
exactes sur 120. Les premiers écarts surviennent à 90 166 en bas
et 90 182 en haut. Aucun décalage temporel n’est appliqué.


Retournement après attaque
----------------------------

Avec les variables GXM1 du test précédent, exécuter depuis native ce
relevé facultatif. La référence EUR démarre au titre. Le test C part
de la carte Ouest et utilise les mêmes commandes de duel.

```sh
python3 -B tests/dice_reference.py "$ROM" build/flip-ref --flip
export GX_CONTINUE_KEYS=../tests/map-dice.txt GX_AFTER_DICE=../tests/map-third.txt
export GX_FLIP_KEYS=../tests/map-flip.txt GX_FLIP_TRACE=1
GX_BOARD_TRACE=hf make -f pc.mk test-entry >build/hostf.log 2>&1
GX_BOARD_TRACE=wf make -f pc.mk test-entry-windows >build/winf.log 2>&1
python3 -B tests/compare_dice.py build/flip-ref build/hostf.log build/winf.log build/hf build/wf --flip
python3 -B tests/compare_flip.py build/flip-ref build/hostf.log build/winf.log
unset GX_CONTINUE_KEYS GX_AFTER_DICE GX_FLIP_KEYS GX_FLIP_TRACE
```

La carte 4507 est posée à 27 313 puis retournée par l’attaque à
28 601. L’effet est mis en file à 28 845 et retire la cible 4768
à 29 509. Le cimetière du joueur contient 4507 dès 29 588 sur PC
et à 29 589 sur DS. Sur les 14 652 compteurs communs après 15 000,
14 647 concordent pour les emplacements, cimetières et files observés.
La carte 5418 reste couverte uniquement par les tests isolés.

Sur 30 000 mises à jour, les deux cibles produisent les mêmes traces
et les mêmes 23 paires d’images échantillonnées. Par rapport à la DS,
29 135 des 29 266 compteurs communs concordent pour les douze champs
de jeu, 27 995 avec l’horloge. Dix-neuf écrans inférieurs sont exacts.
Tous les échantillons de l’écran supérieur diffèrent.


Résolveurs d’effets
-------------------

Le registre statique pc/resolve/registry.inc fournit les déclarations
et les branches de résolution. Les deux premiers lots incluent directement
60 unités d’origine. La routine 0221e194 utilise le tableau typé du
déclencheur pour traiter plusieurs zones. La vue originale déclarait un
tableau à une seule case. Les tests couvrent une puis trois zones, dont
le cas particulier de la carte 0x1aa9.
Les deux fonctions sans paramètre ont un adaptateur distinct. Le build
compile ces fichiers versionnés sans générer de code.

Le premier lot ajoute 31 résolveurs, soit 49 entrées EUR. Sur les deux
plateformes, tests/resolver_batch.inc vérifie une branche par effet
pour les deux camps. Neuf cas par camp portent sur une absence de
commande, par exemple un index de carte périmé. Cela ne valide pas
tous les effets en jeu. Le deuxième lot ajoute 30 résolveurs associés à
59 entrées. Le test resolver_steps.inc contrôle les deux camps et plusieurs
reprises après une demande de dé, un parcours de cimetière et un mélange.
Le troisième lot raccorde 30 résolveurs, soit 44 entrées, et 16 fonctions
partagées. Les deux effets de dé et deux effets de combat utilisent le
même fournisseur de modification des caractéristiques. Le test
resolver_moves.inc couvre notamment quatre chemins du cimetière vers
le deck, la présentation de la première carte et les requêtes de choix.
Le quatrième lot ajoute 35 résolveurs pour 48 entrées. Sur 50 candidats,
48 ont compilé strictement sous Linux et 49 en PE. Parmi les 48, quinze
avaient des déclarations incompatibles avec le fournisseur. Neuf adaptations
de prototypes ont été préparées ponctuellement avec Coccinelle, contrôlées
par diff et versionnées. Les 26 autres fonctions retenues sont incluses
sans modification. Les tests resolver_contracts.inc vérifient notamment
les points de vie, les durées et le refus d’une cible remplacée.
Le cinquième lot ajoute 30 résolveurs pour 70 entrées. Sur les 42 unités
étudiées, 37 compilent strictement sur les deux cibles. Onze de ces
37 présentent un désaccord de signature. Le lot conserve 24 unités
inchangées et six avec une déclaration corrigée par unité. Les tests
resolver_requests.inc vérifient les deux issues du pile ou face,
la valeur 700 du Masque de Faiblesse et les demandes de pioche.
Le sixième lot ajoute 30 résolveurs pour 147 entrées. GX_CHAIN transmet
les deux pointeurs. Six fonctions reçoivent le maillon précédent avec
GX_RECORDS. Trois exigent sa présence. Les quinze utilisateurs de
GX_CONTEXT_FLAG transmettent une indication de présence aux contrôles
021ff3bc, 021ff400, 0220b258 et 022013d4 qui ignorent cet entier.
Ne pas utiliser cet adaptateur si la fonction lit le maillon précédent.
Neuf paramètres inutilisés ont été retirés hors build avec Coccinelle.
Deux autres fonctions indiquent explicitement le premier argument ignoré.
Les tests resolver_chain.inc contrôlent notamment la modification du
maillon précédent et la désactivation de la case avant la commande 0x43.

Le septième lot ajoute 33 résolveurs pour 75 entrées. Dix unités sont
incluses sans modification. Pour les 23 autres, les corrections de type
préparées avec Coccinelle conservent les adresses des déclencheurs et
les masques de cases de 32 bits. Les sources C sont versionnées.
Le contrôle de cible 0220e518 et Ov002_TryDestroySlot utilisent le C
original. Ov002_DestroySlot conserve le pointeur hôte au lieu de le
réduire à un entier. Les tests resolver_slots.inc vérifient entre autres
le refus de détruire 1645, la sélection du combattant adverse, le gain
de 1 000 PV pour Soul Taker et la défausse des deux cartes du dessus
du deck adverse pour Assault on GHQ.

Le huitième lot ajoute 32 résolveurs pour 109 entrées, dont 13 sources
C inchangées. Les signatures de sept délégations à un argument ont été
adaptées hors build avec Coccinelle. Une huitième délégation placée
dans un switch a été corrigée manuellement. Le calcul des PV 02210104
est partagé par le dispatch et les appels internes. Son second argument
est inutilisé comme celui de 0220e74c. Les tests resolver_life.inc
contrôlent les montants et les destinataires des modifications de PV,
dont les 800 points de dégâts de Dragon’s Gunfire et les 200 points
récupérés par Marie the Fallen One.

Le neuvième lot ajoute 35 résolveurs pour 82 entrées. Il compile 19
unités originales directement et conserve 16 adaptations en C. Le test
resolver_zone.inc distingue les retours en main et dans le paquet par
la commande 0x40. Il vérifie le propriétaire, la destination et le rejet
d’une copie périmée pour les deux joueurs. Il vérifie aussi le retour
depuis le cimetière par 0x3f et les états de sélection de trois effets.

Le dixième lot ajoute 36 résolveurs pour 48 entrées. Sur les 75 candidats
analysés, 24 unités passent directement les deux compilations et le
contrôle des signatures. Douze autres appelaient huit fonctions avec un
argument en trop. Ces appels ont été adaptés hors build avec Coccinelle.
Le test resolver_forward.inc utilise les ressources EUR pour charger le
texte des menus. Ses 37 cas vérifient notamment les trois listes de jetons
(deux, trois et quatre cartes), les pioches, les dégâts et le propriétaire
de la carte. Les cas qui s’arrêtent sur une condition initiale ne couvrent
pas la suite de l’effet.

Le onzième lot ajoute 37 résolveurs pour 62 entrées. Seize utilisent
directement les sources originales. Les autres conservent les pointeurs
de carte, de cible et de déclencheur à leur largeur native. La sélection
dans une liste reste un indice entier. Les tests de transfert couvrent
notamment trois cartes distinctes d’Ojamagic suivies d’un mélange, le
retrait de Strike Ninja et le passage du paquet au cimetière après une
réponse de sélection. Ces tests appellent le moteur avec des états
préparés. Ils ne mesurent pas la fréquence de ces effets en campagne.

Le douzième lot ajoute 32 résolveurs pour 58 entrées. Les sélections
de type 8 utilisent le déclencheur courant et les filtres typés PcFit.
Seule la référence EUR du filtre est stockée dans la structure du duel.
Le test resolver_slot_picker.inc compare sélection locale et choix de
l’IA avec trois effets, pour chaque joueur, et contrôle le refus d’une
case vide. Le test resolver_field_filter.inc vérifie notamment les deux
destructions et les 800 points de Clay Charge ainsi que la relance de
Needle Wall. Le contrôle ABI lit la liste complète de Make et vérifie
chaque membre de l’archive octet par octet pour écarter les objets périmés.

Le treizième lot ajoute 30 résolveurs pour 85 entrées. Les déplacements
vers la main et le cimetière utilisent pc_move_trigger_slots avec un
pointeur natif et un masque de 32 bits. Le test resolver_slot_moves.inc
contrôle notamment les cases incluses et exclues de Chimeratech, les
deux camps du Sphinx, les effets sur le maillon précédent et le passage
sur 16 bits des points de vie de Sebek. Il distingue les commandes mises
en file et les sorties anticipées.

Le quatorzième lot ajoute 33 résolveurs pour 85 entrées. Le filtre de
main 022107b4 est appelé directement par l’IA et retrouvé par référence
EUR pour une sélection locale de type 7. Le test resolver_hand_filter.inc
vérifie notamment le joueur, la zone, la copie choisie et le lien précédent
pour le filtre de Serial Spell.
La même suite vérifie le retour au paquet du Maillet magique, les deux
pioches de Super Rajeunissement et le sacrifice puis les 750 dégâts
d’Ectoplasmer. Les états préparés ne couvrent pas toutes les branches.

Le quinzième lot ajoute 38 résolveurs pour 88 entrées. Le joueur qui se
défausse est un entier. La carte correspondante est retrouvée par la
primitive de défausse. Les effets qui copient une carte passent par le
même répartiteur natif. Le test resolver_discard.inc vérifie l’ordre des
défausses et des pioches de Destruction de Carte, la sélection dans la
main adverse et la restauration des identifiants après copie. Il couvre
notamment une copie suspendue de Fire Darts avec trois réponses préparées
et 1 100 dégâts. Le test de Royal Tribute applique les indicateurs
d’ouverture de main en conservant la file pour inspecter les commandes.

Le seizième lot ajoute 31 résolveurs pour 156 entrées. Les messages de
choix distinguent les indices du dictionnaire EUR des chaînes natives.
Le filtre 021e7584 exclut les cases déjà sélectionnées. Les commandes de
déplacement conservent le pointeur du déclencheur et le masque des cases.
Le test resolver_prompts.inc reprend Painful Choice après le classement
des cinq cartes. Il contrôle le destinataire, les six valeurs transmises
et la conservation de la valeur suivante. Il vérifie aussi la réponse
unique de D.D. Designator, la reprise de Last Will et les trois drapeaux
du maillon précédent pour Solemn Judgment.

Le dix-septième lot ajoute 33 résolveurs pour 62 entrées. Trois effets
partagent Ov002_ChangeEquipTarget. La commande 0x42 conserve les deux
cases sur 16 bits et le joueur dans le bit haut du numéro de commande.
Le test resolver_equipment.inc contrôle le cas sans cible précédente,
les défausses successives de The Law of the Normal, la reprise de Cyber
Jar et l’annulation par Spell Vanishing. Le déplacement d’un équipement
déjà lié reste à comparer avec la console. L’essai Coccinelle a porté
sur 36 copies isolées, avec 23 fichiers modifiés et un témoin entier
inchangé. Les sources relues sont compilées directement.

Le dix-huitième lot ajoute 33 résolveurs et 52 entrées. Les filtres
de main et de fusion consultent le propriétaire courant de la liste.
Le test resolver_fusion.inc contrôle les changements de joueur et de
masque, ainsi que la sélection d’une autre carte. Pour Life Absorbing
Machine, une seule des trois entrées de la chaîne est admissible et
901 points donnent une commande de gain de 450 points. Les tests de
fusion sur terrain vide contrôlent le refus, sans démontrer la réussite
de toutes les invocations ni l’exactitude des choix de l’IA.

Le dernier lot ajoute cinq résolveurs. Pour le rituel 4677, les essais
couvrent le refus sans offrande, l’annulation et la sélection du monstre
4366 après huit niveaux offerts. La pose sur le terrain reste à vérifier.

Les 608 résolveurs sur 608 sont enregistrés. Pour les étapes précédentes,
65 débuts sur 125 et 30 choix sur 74 sont raccordés à ce stade.
Le premier lot de 30 fonctions reprend les unités C entières.
Les tests passent par la table EUR pour les deux camps. Ils vérifient
notamment le choix du joueur de Mooyan Curry et, pour Clay Charge,
les commandes de retournement avant et après les 30 temps d’attente.
Le deuxième lot associe 11 unités inchangées et 19 adaptées. Il vérifie
les coûts de 1 000, 2 000 et 3 500 points, la transmission de la valeur
du maillon précédent pour Serial Spell et les cibles des deux joueurs.
Les cinq premières cibles sont dans le déclencheur. À la sixième,
Ov002_AddTarget enregistre le curseur de la liste circulaire. Le test
contrôle cette transition et le rejet des copies devenues obsolètes.
Le choix 0223f684 est partagé par 244 entrées. Le test du joueur vérifie
les tuiles de la question 0x45 avec un nom de carte, le retour après
annulation et la copie sélectionnée. L’IA cible la même carte adverse
pour 0x13e3 et 0x13e9. Ces cas locaux ne constituent pas une comparaison
avec une DS. Le relevé de resolver_abi.py compte séparément les lignes
dont le début et le choix sont raccordés ou absents dans la table EUR.
Le troisième lot couvre 15 débuts et 15 choix. Le test Seismic Shockwave
sélectionne trois zones adverses distinctes, rejette chaque doublon et
contrôle les trois commandes. Les essais de défausse vérifient les bits
des requêtes, et celui de la liste de trois cartes contrôle leurs copies
et leur ordre de sortie. Le quatrième lot ajoute 16 débuts et 14 choix.
Riryoku sélectionne deux monstres actifs de camps opposés. Le test
contrôle les numéros de copie et le rejet du doublon. Water Dragon
désigne deux Hydrogeddon puis un Oxygeddon dans le cimetière.
Le cinquième lot ajoute 19 débuts et 11 choix. Les essais vérifient
les quatre coûts de HERO Flash dans l’ordre EUR, les deux sélections
de Bubble Shuffle, trois zones distinctes avec Ojama King, la copie
de Riryoku par Serial Spell et la restitution de son identifiant.
Le test de Ra contrôle le coût de 7 999 points quand le joueur en a
8 000. Ces cas isolés exercent des branches précises des effets.
Le sixième lot ajoute 14 débuts et 16 choix. Les filtres de la main
lisent le propriétaire courant avec pc_list_owner. Pour le renvoi
d’un sort, le test vérifie que le filtre utilise le maillon précédent
puis que la carte active redevient propriétaire de la sélection.
Deux autres essais contrôlent le choix de deux zones libres distinctes
et celui de deux monstres alliés puis d’un adversaire.
Le dernier lot ajoute dix débuts et deux choix. Pour Strike Ninja,
le test appelle le contrôle d’activation d’origine avec un cimetière
vide, un seul monstre TÉNÈBRES, puis ce monstre et un autre d’attribut
différent. Après ces trois refus, un deuxième monstre TÉNÈBRES
autorise l’effet. Le test ouvre alors la liste
avec les scripts 3D et un observateur de demandes sonores, vérifie
les deux entrées et injecte le résultat d’annulation.
Le relevé statique couvre 124 débuts sur 125 et 73 choix sur 74.
Sur 1 706 lignes, 1 704 ont les deux étapes couvertes ou absentes.
Le début de Cocoon of Evolution (0x0fee) et le choix 02242570
(0x1445) provoquent toujours un arrêt explicite.
L’audit resolver_abi.py compare les noms des résolveurs au catalogue
et signale tout début ou choix manquant en dehors de ces deux cas.
Pour inventorier ces deux groupes, passer Start ou Choose à
tests/ast/resolver_graph.py avec les objets de référence disponibles.
Chaque cas testé couvre une branche et deux camps. Les autres branches
et les choix d’activation sont à vérifier séparément.
Pour rejouer les contrôles depuis native après
les deux builds, avec ZIG et les ressources privées déjà configurés :

```sh
make -f pc.mk test-eur test-eur-windows
make -f pc.mk test-resources test-resources-windows
python3 -B tests/ast/resolver_abi.py
python3 -B tests/ast/resolver_graph.py >build/resolver-graph.tsv
```

Le contrôle ABI utilise les types LLVM des appels et les positions des
symboles partagés. Il ne prouve pas la compatibilité des champs internes.
Le dernier outil requiert les inventaires historiques raw34 et ast-review
et se limite à orienter les lots. Aucun de ces objets historiques ne
participe à la liaison.

### Sauvegarde EUR en test isolé

Depuis native, avec le compilateur Win64 et le préfixe Wine de test configurés,
exécuter `make -j2 -f tests/backup.mk backup-tests` puis
`bash tests/backup_roundtrip.sh build/map287/map.bin`. Le script crée un
répertoire privé unique dans build. Il faut un instantané GXM1 local.
Chaque fichier inscriptible est créé exclusivement. La relecture dans un
second processus ouvre le fichier en lecture seule.

Le test appelle les commandes de scénario 16 et 18 directement, avec cinq
valeurs de points de contrôle. Il compare les 256 Kio des deux plateformes,
puis vérifie la rotation des huit blocs, le repli après corruption et le
refus d'une image sans copie valide. Les 584 octets après la structure
de scène sont conservés à la lecture. Cette vérification ne couvre pas
l'ouverture du menu en campagne ni la comparaison avec une écriture DS.

Avec ROM défini et les ressources privées préparées dans build, lancer
`bash tests/save_script.sh`. Le test isolé charge BSC/SYSMSG_SAVE.bysc
avec les fenêtres partagées de la carte. A confirme et B annule. Les deux
exécutables comparent leurs fichiers après chaque scénario. L'écriture
doit avoir lieu pendant SaveGame à l'instruction 29, entre les deux
changements de SetFold. Le test rouvre le fichier en lecture seule.
Le parcours intégré ci-dessous utilise la référence DS indépendante.

### Retour au dortoir et reprise

Depuis native, définir ROM et ZIG avec des chemins absolus, WINCC et WINAR
comme au début de ce document. Préparer les fichiers privés du duel et les
captures d'entrée eur-pixels selon la procédure du chapitre sur la carte.
Les captures utilisent un dossier neuf et une copie du support vierge
de test. Les deux premières commandes sont inutiles si la nouvelle capture
map-ref contient déjà map-full.bin et keys.txt.

```sh
python3 -B tests/map_reference.py "$ROM" build/map-ref
python3 -B tests/compare_map.py build/map-ref
python3 -B tests/dice_reference.py "$ROM" build/return-eur --home
bash tests/return_room.sh map-ref eur-pixels build/return-eur
```

La référence part du titre. Le port part de la carte Ouest avant la
rencontre. GXM2 fournit les mêmes compteurs et l'image complète du joueur,
avec boîte aux lettres et collection. GXM1 ne contient que les 3 108
premiers octets. Le jeu choisit le deck, dispute le duel et lance
SYSMSG_GOHOME après la défaite. Dans la chambre, sélectionner le lit puis
Sauvegarder et confirmer. Le banc de tests utilise return-room.txt pour
ces entrées. Le script EUR appelle SaveGame au compteur 91 153. La DS
passe plusieurs rafraîchissements au même compteur pendant l'écriture.

Pour essayer la fenêtre Windows sous Wine, depuis build, choisir un
nouveau chemin privé à chaque partie. Un nom déjà utilisé est refusé.

```sh
session=$(mktemp -d session.XXXXXX)
GX_TEST_BACKUP_NEW="$session/partie.bin" wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin map-ref/map-full.bin
wine direct/win64/gx-duel.exe "Z:$ROM" duel-records.bin pc-scripts.bin "--resume-test=$session/partie.bin"
```

Utiliser uniquement les fichiers bruts de test de 256 Kio. Le second
lancement lit un fichier existant et reprend après le choix Continuer.
Pour sauvegarder à nouveau, définir GX_TEST_BACKUP_NEW avec un autre nom.
Sans cette option le jeu ne dispose pas de support pour écrire et le
gestionnaire d'erreur de lecture peut interrompre la partie.

Sur les 1 114 compteurs suivant la première fenêtre de retour, 1 109
états concordent. Les 45 paires d'images prélevées tous les 25 compteurs
concordent pixel par pixel. Les 17 octets différents dans les parties
jouées se répartissent entre le temps de jeu (158 rafraîchissements),
une référence de script ARM sans propriétaire et les données utilisateur
DWC avec leur CRC. Le test de codec séparé lit les 6 924 octets capturés
pendant l'écriture DS et reproduit les deux blocs compressés de 1 140
octets à l'identique. Aucun octet de la sortie DS ne sert à corriger
la partie native.

### Effets courts et flux stéréo de la ROM EUR

Avec le même exécutable et les mêmes arguments, définir `GX_TEST_SFX=1`
dans le processus du jeu pour activer la sortie WinMM. Par défaut le jeu
reste silencieux. L'ouverture du périphérique est obligatoire si l'option
est activée. Le gestionnaire de sons conserve ses 24 voix d'effets. Il
emprunte les données SDAT de la ROM ouverte, en vérifie les références
SSAR, SBNK et SWAR et décode l'ADPCM à la demande. Le thread de la fenêtre
alimente quatre blocs de 256 paires stéréo à 22 050 Hz. Un blocage du
rendu peut donc couper le son.

Depuis native avec ROM, WINCC, WINAR et Wine configurés comme ci-dessus,
`make -f tests/effect_audio.mk effect-audio` teste le mélange hors ligne
sur les deux cibles. `make -f tests/effect_audio.mk effect-device` ouvre,
alimente en silence et ferme le périphérique deux fois sous Wine.

Le test de régression couvre 101 des 156 effets, puis deux voix superposées,
une variation de hauteur et un fondu. Les boucles, les séquences complexes et
les musiques séquencées restent indisponibles. L'empreinte PCM compare les deux builds
du port. Elle ne mesure pas la fidélité au son de la console. L'enveloppe,
le volume, le changement de hauteur et leur chronologie restent à comparer.

Le lecteur STRM emprunte les deux canaux PCM8 de chaque flux sans export.
Il accepte un bloc sans boucle et suit la fréquence du fichier avec un
compteur rationnel. Le test vérifie les neuf fins de flux et la présence
de canaux distincts. L'ouverture du titre (48) dure 2 038 813 paires à
22 050 Hz. Le mixeur prend en charge les modes 0, 1 et 3 de func_020379f8.
Le mode 2, la réverbération, l'atténuation matérielle et la lecture différée
restent à traiter. Les tests hors ligne ne vérifient ni la synchronisation
du menu avec WinMM ni la fidélité acoustique à la DS.

### Deck de départ et courrier de campagne

Depuis native, avec IMAGE désignant l’image de 6 924 octets capturée dans
la première chambre avant le premier duel et ROM la cartouche EUR privée,
`make -f tests/starter.mk starter-test` compare le deck français de 292
octets et les 2 296 octets de collection sur Linux et Wine. Le jeu charge
deck/default.ydc et le texte 0x29, puis applique Card_Give à chaque carte.
Le test compare la mémoire initialisée à l’image lue en lecture seule.

Mail_Add et la lecture de sauvegarde emploient désormais la même boîte
de 500 octets, y compris les quatre masques à 0x1aa8. Le test de sauvegarde
croisé écrit un événement de campagne sur un fichier neuf et vérifie que
sa répétition après relecture ne crée pas de doublon.

### Listes et courrier du PDA

Depuis native, après préparation des ressources EUR, lancer
`make -f tests/title.mk tree-test ROM=/chemin/vers/baserom_eur.nds`
avec les mêmes variables WINCC, WINAR et WINE que pour le titre.
Le test utilise une boîte en mémoire et ne lit aucune sauvegarde personnelle.
Il parcourt les deux fichiers ITTM de DataRoom, puis lit les 72 messages
disponibles dans chacune des six langues et vérifie les 79 personnalisations.
Il affiche les sujets dans le tampon de tuiles avec les deux icônes
et vérifie les positions de défilement, les états de lecture et la
libération de la mémoire. Il rend les 432 corps de messages avec et sans
nom d’expéditeur selon l’identifiant, puis vérifie les lignes de tuiles
visibles pendant la descente et la remontée. Dans ces conditions, 62 textes
défilent et 7 dépassent 32 rangées. Les empreintes Linux et Wine sont
comparables entre elles. Ces tests isolés ne valident pas la parité DS
ni la navigation depuis le PDA.

### Parcours du PDA depuis le titre

Après `title-run` et le test boutique, utiliser le fichier de test de
deuxième génération produit par l’achat. Depuis native/build, avec la
ROM EUR et les ressources du parcours boutique, choisir un nouveau
répertoire de sortie. Le dernier test utilise le cœur de référence
externe uniquement pour la comparaison, avec sa sauvegarde temporaire.

```sh
python3 -B ../tests/mail_campaign.py "$ROM" parcours/host-buy/host.bin mailbox
cd ..
python3 -B tests/mail_reference.py "$ROM" build/parcours/host-buy/host.bin build/mailbox/inputs.txt build/mail-eur
python3 -B tests/mail_campaign.py compare build/mailbox build/mail-eur
```

ROM doit être un chemin absolu. Prévoir environ 830 Mio pour les images
privées. Le comparateur conserve les 339 paires sans décalage ni masque.
Les deux exécutables entrent dans la messagerie à 753, marquent le courrier
109 comme lu à 866, reviennent au dortoir à 1092 et écrivent à 1597.
La ROM EUR écrit les mêmes 262144 octets. Les deux rechargements croisés
ouvrent le message 110 sans écriture supplémentaire.

Le premier écart de pixels est à 755. La liste s’active à 775 sur PC et
à 783 sur DS. Les indicateurs de lecture concordent pendant les 339 images.
Les pages concordent 326 fois, les écrans du haut 312 fois et les paires
203 fois. Les accès synchrones sur PC n’avancent pas encore l’horloge
d’affichage comme sur la console.

### Académie, tutoriel et duels puzzle

Le build direct compile les unités de scène, les deux listes, la lecture
des illustrations et les tables d’étapes de l’overlay 10. Le courrier et
l’académie partagent les commandes de liste, les fichiers de sprites et
la gestion des animations. Le moteur vidéo traite les sprites bitmap
directs des deux écrans, y compris le coefficient de transparence.

Depuis le répertoire des ressources de test, après `title-run`, indiquer
le chemin absolu de la ROM et une copie du fichier de test obtenu après
la défaite du premier duel et le coucher au dortoir. Les noms des dossiers
de sortie doivent être libres. La référence indépendante reste facultative.

```sh
python3 -B ../tests/academy_lessons.py "$ROM" "$TEST_SAVE" lessons
cd ..
python3 -B tests/mail_reference.py "$ROM" "$TEST_SAVE" build/lessons/puzzle/input build/puzzle-eur --lessons
python3 -B tests/academy_lessons.py compare build/lessons/puzzle/host.log build/puzzle-eur
```

Les trois parcours relisent les entrées depuis le titre. Linux et Wine
concordent sur la lecture d’une leçon, l’annulation et le puzzle 2.
La défaite inscrit le bit 2 des puzzles joués en mémoire, sans résoudre
le puzzle. B ramène à l’académie à 8222. Sans coucher au dortoir, les
fichiers de test restent identiques. La victoire reste à vérifier.

Sur la référence EUR, le même enregistrement de 8200 entrées, avant le
dernier B, lance le duel à 6139 au tour 9 avec 1500 et 1400 PV. Le retour
à la liste a lieu à 7452 contre 7410 sur PC. Sur les 387 images de 5752
à 6138, les pages concordent 336 fois, les empreintes du haut 301 fois
et celles du bas et des paires 133 fois. Premier écart d’image à 5752,
de page à 5774. A à 5800 peut encore être ignoré sur DS pendant la
lecture des ressources. Aucun délai compensatoire n’est appliqué.

### Sauvegarde après le puzzle

Depuis le même répertoire de ressources, utiliser un nouveau dossier.
Le test de référence occupe environ 1,1 Gio.

```sh
python3 -B ../tests/puzzle_save.py "$ROM" "$TEST_SAVE" puzzle-save
cd ..
python3 -B tests/mail_reference.py "$ROM" "$TEST_SAVE" build/puzzle-save/input build/puzzle-save-eur --lessons
python3 -B tests/puzzle_save.py compare "$TEST_SAVE" build/puzzle-save/host.bin build/puzzle-save-eur
```

Avec 11 332 entrées depuis le titre, les trois parcours reviennent à la
carte à 9502 et au dortoir à 9838. Les fichiers Linux et Wine sont
identiques. Le contrôle relit les deux blocs avec leur CRC et recharge
chaque fichier sur l’autre cible pendant 1200 entrées. Le puzzle 2 reste
marqué joué et non résolu. Les indicateurs du tutoriel et des puzzles
concordent avec la DS. Sur 6924 octets décompressés, 35 diffèrent, dont
28 dans les raretés des quatre premiers paquets. Les autres se trouvent
aux positions 0, 0x614, 0x81c à 0x81f et 0x904.

### Liste des duellistes sur le PDA

L’overlay 19 utilise 37 unités C inchangées et 8 adaptées. Les animations
du PDA utilisent la capacité du tableau de la scène. La limite des objets
de script reste de 24. Les trois couches du portrait passent par les mêmes
lecteurs de cellules que les autres scènes. Les palettes arrivent au VBlank.

Depuis le répertoire de test, avec le fichier produit par le puzzle :

```sh
python3 -B ../tests/pda_records.py "$ROM" puzzle-save/host.bin records
cd ..
python3 -B tests/mail_reference.py "$ROM" build/puzzle-save/host.bin build/records/input build/records-eur --pda
python3 -B tests/pda_records.py compare build/records build/records-eur
```

Entrée à 753, adversaire 69, R masque puis réaffiche les textes. La
destination reste indisponible et B ramène au dortoir à 1018. Linux
et Wine ont les mêmes états et empreintes, sans nouvelle écriture.
Sur les 265 images EUR, 235 écrans supérieurs, 135 inférieurs et
135 paires concordent. Les pixels divergent dès 755. Le chargement
est plus rapide sur PC. Dès la première liste DS initialisée à 768,
232 des 248 états en étape 1 concordent. Les données de l’overlay
précédent sont encore présentes lors de la demande de scène. Le
déplacement autorisé, les listes longues et la liste vide restent
à vérifier en campagne.

### Placard et titre du joueur

L’overlay 17 partage les banques d’animations du PDA. La copie de
tuiles avant le changement de profondeur de couleur et les palettes
déjà chargées sont gérées dans le transfert graphique commun. Les tests
de ressources vérifient les deux moteurs et le rejet des destinations
invalides. Le placard garde ses propres boutons, listes et personnages.

Depuis native/build avec ROM absolue, les ressources privées et une
copie issue de puzzle_save.py, utiliser des répertoires de sortie neufs.

```sh
python3 -B ../tests/closet.py "$ROM" puzzle-save/host.bin closet
python3 -B ../tests/closet.py save "$ROM" puzzle-save/host.bin outfit
cd ..
for sample in closet outfit; do
    python3 -B tests/mail_reference.py "$ROM" build/puzzle-save/host.bin "build/$sample/input" "build/$sample-eur" --closet
done
python3 -B tests/closet.py compare build/closet build/closet-eur
python3 -B tests/closet.py compare-save build/puzzle-save/host.bin build/outfit build/outfit-eur
```

Linux et Wine ouvrent vêtements et disque, refusent l’esprit absent,
prévisualisent le titre 42 puis restaurent le 41. Retour à 1368. Sur
780 images identiques entre cibles, 721 écrans supérieurs, 362 inférieurs
et 347 paires égalent la référence EUR. Premier écart à 588. Les états
initialisés concordent 729 fois sur 755, premier écart à 611.

Le second parcours confirme le titre 42, sort à 998 et sauvegarde au lit
de 1488 à 1507. Les deux copies de génération 1000000003 passent le
contrôle CRC. Chaque cible retrouve le titre de l’autre. Seul le temps
de jeu diffère de la sauvegarde EUR décompressée (+5 images). Les
esprits possédés et le déblocage d’un titre restent à vérifier.

### Listes de l’éditeur de deck

Le test isolé utilise les objets du jeu pour remplir le coffre, répartir
les cartes, reconstruire les listes et regrouper les exemplaires. Il ouvre
une copie du périphérique en lecture seule. Depuis native avec la copie
du placard, puis avec celle de la boutique, utiliser un dossier EUR neuf
par essai et le même périphérique en entrée des deux commandes.

```sh
python3 -B - <<'PY' >build/deck-input
keys = {40:1, 110:1, 510:16, 526:128, 542:1, 642:1}
for i in range(1150):
    print(keys.get(i, 0))
PY
IMAGE=build/outfit/host.bin
python3 -B tests/mail_reference.py "$ROM" "$IMAGE" build/deck-input build/deck-eur --deck
make -f tests/title.mk deck-test ROM="$ROM" IMAGE="$IMAGE" STORE=build/deck-eur/store.bin
```

La DS entre en mode 10 à 704. À 1149 le deck de 292 octets et les
26 600 octets des listes (du coffre aux sections par exemplaire)
correspondent sous Linux et Wine pour les deux inventaires, 40 et
45 cartes. Les dix tris, les 13 Magies et le transfert en réserve de
4008 sont testés séparément. La comparaison exclut les pointeurs.
Le parcours de campagne avec modification et sauvegarde figure dans la section GXS4.

### Recettes de deck sur périphérique jetable

Le test précédent passe par l’initialisation et la fermeture du magasin
de cartes de l’overlay 6. Il charge aussi les 32 modèles du catalogue en
test isolé. Les inventaires testés en campagne n’ont encore aucun modèle
débloqué. Pour préparer trois recettes personnelles et une quatrième au
CRC erroné, reprendre les entrées et la capture du placard ci-dessus.

```sh
python3 -B tests/recipe_fixture.py build/outfit/host.bin build/deck-eur/store.bin build/recipes.bin
python3 -B tests/mail_reference.py "$ROM" build/recipes.bin build/deck-input build/recipe-eur --deck
make -f tests/title.mk deck-test ROM="$ROM" IMAGE=build/recipes.bin STORE=build/recipe-eur/store.bin REPAIR=build/checked REFERENCE=build/recipe-eur/device.bin
cmp build/checked-host.bin build/checked-win.bin
```

Chaque cible refuse d’écrire dans la source. Sur la nouvelle copie,
le chargement invalide la signature de la recette 17. Les 262 144 octets
concordent avec le périphérique EUR réparé. Le test enregistre ensuite
le deck en 17, efface la recette 31 et rouvre le fichier pour vérifier
les emplacements 0, 17, 31 et 49. Ces deux opérations sont testées
directement dans le moteur et restent à vérifier par les menus.

### Consultation depuis le disque de la chambre

Avec le dossier GXS4 et la copie de test préparés ci-dessus, ces entrées
passent par Continuer, le disque et ses menus. Utiliser un chemin absolu
pour la ROM et des répertoires de sortie neufs.

```sh
make -f tests/title.mk title-run ROM="$ROM"
(cd build/achat && python3 -B ../../tests/card_menus.py "$ROM" ../checked-host.bin menus)
for mode in 16 18 20; do
    out=build/achat/menus/$mode
    python3 -B tests/mail_reference.py "$ROM" build/checked-host.bin "$out/input" "$out/eur" --card-menus
    python3 -B tests/card_menus.py compare "$out" "$out/eur"
done
```

La capture de référence utilise la DS émulée uniquement pour le test.
Chaque essai part de la même copie et vérifie les 262 144 octets après
retour dans la chambre. Les états comparés comprennent le mode, la
disponibilité des pages, les sélections et les compteurs de cartes.
Ils ne couvrent pas l’ensemble de la mémoire. Résultats Linux et Wine
identiques sur ces champs, avec les écarts suivants face à la DS.

| Mode | Vérification à l’entrée 1010 | États identiques | Paires d’écrans identiques |
| --- | --- | --- | --- |
| 16 | Recette de 40 cartes | 627/686 | 21/686 |
| 18 | 31 interdites, 53 limitées, 11 semi-limitées | 435/496 | 4/496 |
| 20 | 29 cartes dans la liste du paquet choisi | 632/686 | 15/686 |

Premier écart visuel à 707 pour les trois menus. Les premières divergences
d’état apparaissent à 710, 705 et 725 respectivement. Les trois retours
ont lieu à la même image que sur DS. Aucun échange sans fil testé ou activé.
La table EUR 020fa0e0 alimente le lecteur commun de géométrie. La liste
des limites s’arrête au dernier identifiant valide, sans la lecture hors
table de la version DS. Les compteurs correspondent sur ce fichier. À l’image DS 1010 (entrée
native 1011 avant mise à jour), le comparateur exige aussi les 51 848 octets
identiques du début de CardStore pour chacun des trois menus. Les anciennes
captures sans menu-store.bin nécessitent une nouvelle observation pour ce test.
Dans le mode 18, l’identifiant observé à cette image après la table de 1 460
entrées vaut 5444. Sa limite vaut 3, donc il ne change aucune liste. Ce relevé
ne garantit pas la même valeur pour tous les états mémoire de la DS.

### Contrôles de fidélité du code EUR

Depuis `native`, avec les mêmes variables de compilation et de Wine que
pour le port, lancer les tests de comparaison et construire les deux
contrôles qui lisent la ROM privée.

```sh
make -j3 -f tests/title.mk review-tests \
  build/direct/host/progress-records build/direct/win64/progress-records.exe \
  build/direct/host/collection-records build/direct/win64/collection-records.exe
ROM=$(realpath "$ROM")
cd build/solo
for test in progress-records collection-records; do
  "../direct/host/$test" "$ROM" && wine "../direct/win64/$test.exe" "Z:$ROM" || exit 1
done
```

Les tests isolés observent les frontières des commandes. Les deux tests
sur ROM travaillent en mémoire et ne lisent aucune sauvegarde personnelle.
Le détail des écarts et des limites figure dans
`docs/batches/type-only-review.md` à la racine du dépôt.
