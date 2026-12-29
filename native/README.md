# GX Spirit Caller EUR sur Windows x64

## Jouer en solo

Sur la branche `worker/win64-34a5`, lancer **gx-duel.exe**. Le jeu compile
directement les sources C et C++ et affiche les deux écrans. La campagne
a atteint les crédits puis la reprise avec des fins de manche accélérées
dans le banc de tests. L’exécutable interactif ne contient pas cette aide.
Le rendu du duel, le son et plusieurs comportements restent incomplets.
Essais Win64 sous Wine uniquement. Voir [les mesures](pc/README.md).

### Préparer une copie privée

Depuis `native/` sous Fedora, avec GNU Make, Python 3, Zig et les variables
`ROM` et `ZIG` définies par des chemins absolus, choisir un dossier neuf.
Python extrait les ressources locales une seule fois. La compilation du
jeu et son lancement ne dépendent pas de Python.

```sh
export WINCC="$ZIG cc -target x86_64-windows-gnu" WINAR="$ZIG ar"
export SOURCE_DATE_EPOCH="$(git log -1 --format=%ct)"
make -j3 -f pc/release.mk release-windows
python3 -B tests/prepare_duel.py "$ROM" --solo build/solo
cp build/direct/win64/gx-duel-release.exe build/solo/gx-duel.exe
cd build/solo
wine gx-duel.exe --play "Z:$ROM" partie-01.bin
```

Conserver dans le même dossier privé `gx-duel.exe`, `duel-records.bin`,
`pc-scripts.bin` (GXS6) et `sfx.bin`. La ROM EUR AYXP reste à part.
Ne distribuer ni la ROM ni les données extraites.

### Lancer sous Windows

Ouvrir PowerShell dans ce dossier. Pour une nouvelle partie, exécuter

```powershell
.\gx-duel.exe --play "D:\Jeux\baserom_eur.nds" partie-01.bin
```

Sauvegarder dans le jeu avant de quitter. Pour reprendre, choisir un nouveau
fichier de sortie suivi du fichier de la session précédente, puis sélectionner
Continuer au titre.

```powershell
.\gx-duel.exe --play "D:\Jeux\baserom_eur.nds" partie-02.bin partie-01.bin
```

Le jeu crée une copie exclusive. Il refuse d’écraser un fichier existant.
Le fichier précédent reste en lecture seule. La reprise requiert une partie
effectivement enregistrée dans le jeu. Échap ferme la fenêtre sans sauvegarde
automatique.

Les flèches déplacent le curseur. Z et X correspondent à A et B, Entrée
à Start, Retour arrière à Select, Q et W à L et R, S et A à X et Y.
Le bouton gauche de la souris commande le stylet sur l’écran inférieur.
Avec `--play`, la sortie stéréo est active par défaut. Définir
`GX_TEST_SFX=0` pour jouer sans sortie sonore. Les essais audio sont décrits dans
[le guide technique](pc/README.md).

## Archives du prototype

Les instructions ci-dessous documentent l’ancienne branche basée sur
`0b004dd12994877aade8f908e48beb52c77b14e2`. Pour le port actuel, utiliser
les commandes ci-dessus.

## Compiler sur Fedora

Depuis `native/` dans le worktree basé sur `0b004dd12994877aade8f908e48beb52c77b14e2`,
avec Python 3, pip, GCC et GNU Make 4.3 ou ultérieur. Adapter ROM à sa copie
privée AYXP si le worktree se trouve ailleurs. La préparation vérifie le
SHA-1 avant de lire NitroFS et les tables du programme principal et des overlays 0 et 11.

```sh
python3 -m pip install --target build/tool ziglang==0.13.0
export ROM=../../../orig/baserom_eur.nds
make resources
make bundle
```

Avec Zig 0.13.0 déjà installé, omettre pip et ajouter `ZIG=/chemin/vers/zig`
à make. Relancer impérativement `make resources` pour les anciens paquets NFS2.
Régénérer aussi les paquets EV02. Le format EV03 contient les six chemins de masques.
Copier ensemble sur son PC les fichiers de `build/win64/` suivants.
Conserver la ROM, les données extraites, les captures et les sauvegardes
en privé. Respecter les licences et mentions tierces du dépôt.

- `gx.exe`, exécutable PE32+ x86-64
- `title.bin` (G2D5), `character.bin` (CHR2), `map.bin`, `event.bin` (EV03), `card.bin` (NFS2), `banks.bin`, `sfx.bin`
- `keyboard.bin`, `creation.bin` pour les banques 5 et 14
- `opening.wav` issu de la copie locale

Lancer `gx.exe`. Le code 2 signale un problème de données. Les deux écrans
de 256 × 192 sont empilés et agrandis deux fois par GDI. Cliquer sur
l’écran inférieur pour le stylet. Entrée ou Z correspond à A, X ou Retour
arrière à B, F2 à Start, Échap ferme la fenêtre. Attendre « Nouveau jeu »
ou passer l’animation avec A, puis valider avec A ou cliquer sur le texte.

## Comparer les images

Tests facultatifs sur Fedora avec NumPy, Wine et le cœur DeSmuME 2015
libretro installé sous `/usr/lib64/libretro/desmume2015_libretro.so`.
La ROM est ouverte dans un répertoire temporaire privé vierge, sans
sauvegarde, avec la langue française. Le PE ne charge aucun émulateur.

```sh
export ROM=../../../orig/baserom_eur.nds
export WINEPREFIX="$PWD/build/wine-test" WINEDLLOVERRIDES='mscoree,mshtml=' WINEDEBUG=-all
make parity
make parity-wine
make parity-checked
make trigger-test
make lz-test
wine build/win64/gx.exe --smoke
```

Les deux premières cibles testent respectivement GCC et le PE sous Wine.
La troisième utilise UBSan. Le test smoke
envoie des messages à la fenêtre Win32 et se termine avec succès après 502 affichages. Il coupe le son.

`tests/compare.py` envoie les mêmes entrées à `--trace` et à la référence
indépendante `tests/reference.py`. Chaque ligne de l’entrée standard
contient le masque clavier DS, le contact, x et y. Chaque réponse binaire
contient 98 304 valeurs RGB555 little-endian, écran supérieur en premier.
Le premier fondu visible apparaît à la frame DS 523 et à la frame native 2
(indices depuis zéro). L’offset reste fixé à 521. Aucune recherche de la
meilleure image. Une différence fait échouer le test et conserve la première
paire sous `build/reference/`. Les fichiers d’écart antérieurs peuvent subsister.

| Cas | Entrées au tick natif | Images comparées | Pixels différents haut / bas |
| --- | --- | ---: | ---: |
| title | A à 720 | 820 | 0 / 0 |
| skip | A à 40 et 110 | 210 | 0 / 0 |
| touch | (5,5) à 40 et (128,88) à 110 | 210 | 0 / 0 |
| sea | A à 40, 110 et 1039 | 1042 | 0 / 0 |
| portrait | A à 40, 110, 1039 et 1379 | 1530 | 0 / 0 |

Le test supplémentaire `crossing` continue au-delà du premier portrait.
Il vérifie 4 329 images et le changement de décor après StopSE.
Les trois exécutables ont donné zéro différence sur les deux écrans.

```sh
for exe in native checked-native win64/gx.exe; do
    python3 -B tests/compare.py "$ROM" "build/$exe" crossing
    python3 -B tests/compare.py "$ROM" "build/$exe" chapter
done
```

Les trois tests du titre se terminent sur le fondu au noir. Le test lit aussi la RAM de référence pour
vérifier le numéro de scène, l’étape, la caméra, l’échelle, les plans et la
luminosité. Ces mesures concernent le tampon logique avant agrandissement.
Windows réel, sortie physique, cadence murale, son et autres entrées restent
à vérifier. Le démarrage avant le titre et les sauvegardes DS manquent.

## Code commun et adaptations provisoires

- Le titre et les dialogues utilisent les mêmes plans 2D, palettes, cellules
  animées, mélange, police et entrées. Les positions 20.12 sont arrondies
  dans `host2d.c`. Le dépôt des sprites de dialogue attend la VBlank
  suivante. La carte et les portraits partagent le chargement des banques
  via `func_0201ef90`. Les cinq groupes de carte totalisent 25 séquences.
- `vm_build.py` adapte les fichiers C complets, dont l’interpréteur
  `021b1444`. Les vues de mémoire qui se chevauchent dans le jeu pointent
  dans le même tableau aligné. Le champ du script conserve sa largeur
  de 32 bits. Il contient un index que `card_handle` convertit en pointeur
  natif au moment de l’accès.
  Une vérification refuse les blocs non pris en charge avant exécution.
  La liste EVENT du Makefile compile directement la boucle `021b1ab4`,
  les commandes de fenêtre et de mouvement et la mise à jour des acteurs.
  Le chargement de CH01_1_0 est vérifié. La table de rappels est partielle.
- `card.c` conserve les positions des fichiers de la ROM. Le titre utilise
  les lectures ponctuelles de `0202c0c0`. La carte charge les deux tables
  GAME via `0202c070`, les dialogues passent par `021b3230` et `021b32f4`.
  Les 317 fichiers BYSC de chapitre sont indexés en privé. Une référence
  sur 32 bits évite d’écraser le mot suivant de SystemWork sur PC.
  L’index ne garantit pas la prise en charge de toutes les commandes.
- `host_scene.py`, `map_build.py`, `dispatch.py` et `event_build.py` adaptent
  les accès matériels, les pointeurs et des portions de fonctions. Les cas 2, 4 et 42
  du gestionnaire de scènes sont reliés pour le parcours décrit ici. Le test
  lit aussi en RAM DS les empreintes des cinq acteurs et du masque de collision.
- Le chargement de carte attend les transferts en cours. Le compteur de
  26 ticks du scénario et celui de 22 ticks du chargement ont été supprimés.
  Les transferts du titre utilisent la même horloge que les dialogues. Les rappels de texte et de portraits sont partiels, le fond
  est statique et les effets et musiques après le titre restent muets. Le jeu exécute ses
  commandes PlayBGM, StopBGM, PlaySE et StopSE. La lecture audio et les
  effets aléatoires restent incomplets.
  La chambre, la navigation, la 3D et les duels restent à intégrer.
  Le prototype ne sert ni de référence ni de solution de repli.

## Lectures et décompression

Le lecteur `02038ad4` et la boucle `02038984` découpent les accès à
la cartouche. La lecture du registre VCOUNT est redirigée vers `io_clock.c`.
Le temps de service est estimé pour les lots synchrones à partir des
lectures observées sur la référence EUR. Le coût initial estimé est de
0,5 ms pour un fichier d’un secteur et de 2 ms au-delà, puis
90 µs par secteur et 8 ticks à 33,514 MHz par octet décompressé. Les
attentes de 1 ms viennent du code du jeu. Ce modèle ne prétend pas
reproduire tous les temps d’accès de la console.

Le passage aux banques 11 et 0 utilise la demande `020071a4`, le contrôle
du bit pending dans `020071c4` et le chargement `02006a38` / `020069f4`.
`banks.bin` contient les identifiants, types et tailles de transfert.
Les fonctions restent liées au PE. Le gestionnaire de mémoire DS et
les opérations de cache ne sont pas exécutés. Le coût des deux banques
(139 secteurs, 160 224 octets décompressés) donne quatre intervalles.
La première étape de l’overlay 11 lance ensuite le chargement de carte.

La zone est choisie avec `02019184`. Les sept noms de fichiers de chaque
zone viennent de l’overlay 11. La carte initialise 45 fichiers, 851
transferts et 354 768 octets décompressés sur la partie neuve. Le calcul
donne 21 intervalles. Un intervalle supplémentaire vient du chargement
du décor sélectionné par la position du joueur. En doublant le coût
des secteurs après le titre, la somme passe de 26 à 32 intervalles et
la première instruction passe du tick 257 au tick 263.

Le titre n’impose plus de délai selon le nom d’un fichier. La demande
`02037208` compte les secteurs de l’effet sonore. `sfx.bin` contient
uniquement les tailles des échantillons pour les banques de type 3 à un
instrument, calculées depuis les tables du jeu et de SDAT. Cette prise
en compte du transfert ne joue pas l’effet. Le coût initial a été calibré
sur les petits fichiers de sprites et les lots de la référence EUR.

`021ca400` lit le masque de la région à la position sauvegardée.
`map.c` adapte la branche sans occupant de `021cabbc.s` en C. La table
`021d3188`, le jour de la semaine et les indicateurs de progression
déterminent le décor. Sur la partie neuve, le lieu 6 de la région 2
donne 50. `021af4d8` programme le changement et `021afd10` appelle
`021b0b04` au milieu de sa transition. Ce transfert utilise 66 secteurs.
Le chargement statique de `021b074c` reste partiel. Les effets animés,
les lieux occupés et les décors absents du paquet arrêtent le parcours.

`lz.c` remplace la routine ARM `MI_UncompressLZ8.s`. Le test vérifie
161 flux de la ROM contre le décodeur Python et quatre entrées invalides.
Le chargement des ressources de Nisi ne valide pas leur affichage.

Pendant un script, la boucle consomme déjà l’intervalle où elle exécute
la commande. Seules les VBlank franchies pendant les lectures suspendent
les mises à jour suivantes. Le décor de mer demande un fichier, 86 secteurs
et 51 256 octets décompressés. Le portrait demande quatre fichiers,
46 secteurs et 41 396 octets décompressés. Le test observe les reprises
aux positions 12 et 45 du script. En quadruplant le coût des secteurs
uniquement après le début du script, les suspensions passent de 1 et 1
à 3 et 2 mises à jour. Les données en cache ne sont pas facturées à nouveau.

## Déclenchement du dialogue

`021cffe4` interroge `0201be98` et `0201bf4c` en mode carte. Sur la
nouvelle partie EUR, `0201bddc` passe par `020186c8` et `02013aa0`.
Ce dernier vérifie le bit 0 de SystemWork + 0x8d8, la partie et la
sous-étape. Il produit 0x10100. `021cff9c` engage la transition.
`021cf640` attend que `021af378` indique la fin de la fermeture. Il
relance la sélection via `0201bf04`, `0201c6a0` et `0201c1bc`.
`021b2f98` construit le chemin depuis cet identifiant. Le script reste
suspendu par `021b13f4` jusqu’à ce que la fenêtre et `021ca664`
soient libres. `021b1ab4` peut alors appeler `021b1444`.

`make trigger-test` utilise le linker GNU pour retenir séparément les
deux signaux dans un exécutable de test. Depuis le titre avec A à 40
et 110, la première instruction survient au tick 257, puis 264, 270
et 277 avec des attentes supplémentaires de 7, 13 et 20 ticks.
Le test suspend aussi le script après la première instruction avec
`021b13f4(1)`. Le compteur reste à 4 durant 17 ticks. Après libération,
la deuxième instruction arrive à 275. La version Windows ne contient
pas ces interceptions.

`021b12a4` initialise le script, libère l’ancien via `021b1268` et
réinitialise les bits 19 et 20. La boucle `021b1ab4` consulte le
champ du script par `021b13e4`, la pause par `021b1414` et la fin par
`021b142c`. Une commande non prise en charge arrête le port avec une
erreur distincte de la fin normale du script.
Les branches indisponibles signalées dans `trigger_build.py` interrompent
le parcours. Les rappels de dessin de carte sont encore incomplets.

## Chapitre en mer et création

Le cas `chapter` conserve les appuis de `crossing` puis ajoute A tous les
90 ticks depuis 4410. Les 5 875 images des deux écrans sont identiques à la
référence sous GCC, UBSan et Wine. SHA256 de la séquence de référence
`8e428cc2cef8939e52aaddf6b2ce53ba8f2d32c3f9fe70d5b7c21ded80b568d8`.

- À 4416, le port retardait le second portrait d’une image. Pour les quatre
  fichiers (60 secteurs, 44 904 octets décompressés), le coût de 96 µs
  provoquait deux attentes. À 86 µs la première commande du script arrivait
  trop tôt. À 90 µs le lot coûte 1 059 281 ticks, avec une attente, et la
  première commande reste à 257. Cette estimation commune dépend du modèle
  de lecture et des attentes de `02038984`.
- À 4469, le curseur disparaissait derrière le portrait. Les listes originales
  `02005dac`, `02005d54`, `02005e20` et `02005ca0` ordonnent les sprites
  avant transfert. À 5226, le cache supprimait une relecture du même acteur.
  La référence gardait le compteur de script à 180 de 5221 à 5223.
  `card_reload` conserve l’adresse et rejoue la lecture et la décompression.
- À 5617, le changement de couleur arrivait un caractère trop tard. Le texte
  et les contours partagent désormais l’état de police modifié par `02003f70`.

La condition `021ab6cc`, la sortie `021d0938` et le changement de mode 5
passent par le code du jeu. Le nettoyage `021d0884` est spécifique aux
allocations de carte du port. Aucune ressource 3D n’y est encore allouée.
Le registre conserve le refus immédiat des scènes sans gestionnaire. Avec
`make unbound-test`, la compilation sans les objets de création s’arrête
toujours à l’état 42 avec le code 11. Le PE normal relie la véritable
fonction `Ov014_RunCharaMakeScene`, sa table de pas, les menus, la saisie
et la validation par les fichiers BW. Les banques 5 et 14 sont compilées.
La sortie utilise le cas 42 de `02001540` et la pile de retour `02000d4c`.
La position sauvegardée de `021cb574` à +0x21c est distincte du curseur
à +0x230. Elle évite que la caméra (127,143) remplace le joueur (80,318).

Les données de profil sont en mémoire. Pour reprendre le nom initial du
banc de comparaison, définir `GX_OWNER=DeSmuME` dans l’environnement avant
de lancer le jeu. Le profil accepte au plus dix caractères ASCII imprimables.
Les boutons pilotent le clavier original. La saisie directe des lettres
au clavier PC est réservée au prototype. Le parcours testé utilise le français.

```sh
make unbound-test creation-audit keyboard-abi
make creation-units creation-units-wine keyboard-test keyboard-test-wine keyboard-checked
make keyboard-parity character-route
# Comparaisons strictes encore en échec
make character-parity
python3 -B tests/compare.py "$ROM" build/win64/gx.exe character
```

- Sur les sources sans adaptation de pointeurs, 91/99 unités du clavier
  et 30/30 de la création compilent séparément. Les 16 unités adaptées
  du clavier compilent. Les tests exécutent 80 cycles de ressources,
  la suppression, le stylet, la validation et l’annulation.
- `keyboard_refs.c` conserve les pointeurs x64 hors des 0x3d4 octets du
  clavier. `keyboard_resources.c` résout les tableaux de ressources
  et libère les animations. Les unités du menu utilisent les mêmes
  primitives de texte, banques de cellules, listes OAM et palettes.
  Le routage des écrans suit POWCNT1. Le retour dans une banque recharge
  les fichiers par NitroFS en conservant les adresses des tampons.
- `keyboard-parity` compare 202 images consécutives dès 5900 avec succès.
  `character-parity` compare le gestionnaire isolé à 288 images de la
  référence démarrée au titre. L’index suit le compteur logique en RAM
  et inclut les attentes de lecture. Les écarts haut/bas sont 0/6 à 5963,
  16392/212 à 6061, 0/250 à 6062 et 15921/212 à 6091. Le jeu masque les
  objets lors du remplacement des cheveux et du visage. Le transfert
  synchrone hôte ne restitue pas encore ces états intermédiaires.
- `character-route` passe par le véritable point d’entrée. Avec et sans
  17 ticks d’attente supplémentaires à la saisie, il vérifie le retour
  à l’état 4, le nom DeSmuMa, les attributs 0x52008442 et le démarrage
  du deuxième script. Les valeurs du profil sont aussi contrôlées
  dans la RAM indépendante à 6177. Aucune sauvegarde disque validée.
- Le test intégré `character` conserve le décalage initial de 521.
  Le compteur vaut 489 avant l’initialisation du titre et 490 à son entrée,
  d’après la RAM de la référence. Le port efface aussi les tuiles OBJ lors
  de la remise à zéro des banques. Les deux boucles de chargement des
  polices viennent de `02001b18` et `0200197c`. De 211 images différentes
  sur 6250 à partir de 5898, on passe à 119 à partir de 5963 (six pixels
  sur l’écran du bas). Les lectures synchrones et la phase d’animation
  divergent encore. Un essai de débit différent pour les transferts longs
  avançait la carte d’une image sans résoudre cet écart et a été retiré.
  Aucune image de référence ne sert au rendu.
- Pour CH01_1_1, commandes 28 et 29 de masque via `021af5e0`, `021afd10`
  et `021af5c0`, commande 49 via `021b1bb0`. Les portraits sont chargés
  par identifiant dans deux emplacements. Le port refuse une banque
  incompatible avec les 18 séquences du dessinateur. Les noms spéciaux
  76 à 93 et plusieurs effets animés restent indisponibles.

### Premier choix

```sh
make choice-input
python3 -B tests/choice_boundary.py build/native build/checked-native build/win64/gx.exe
```

Le test de parcours prolonge les mêmes entrées par A tous les 90 ticks dès
6450. Les trois exécutables démarrent CH01_1_0, CH01_1_1, CH01_2_0 et
CH01_3_0. Le parcours normal appelle les commandes 9, 10 et 11 de la
fenêtre Oui/Non et 53 pour le drapeau de la carte. Il s’arrête ensuite
au PC 146 en attendant la commande 44. Le changement de région utilise
`021d1b70`, `021d1d30` et `021cfbcc`. Le fondu arrive au rechargement
de vue `021ce324`, qui reste bloqué explicitement.
Le chargement du curseur reste spécifique à la carte en mode 1 et au
sélecteur en mode 0. Les sprites, le texte et les entrées utilisent
les primitives communes. Les autres modes restent bloqués.

Régénérer les ressources avec `make resources` pour inclure les deux
fichiers PACK français. `choice-input` est un banc isolé sous UBSan et Wine.
Il démarre la VM au PC 67 du vrai script, hors du parcours jouable.

- La commande 9 d’origine lit les messages 1136 et 1137, puis le banc
  exécute le rendu et libère les deux chaînes huit fois. Il contrôle
  séparément le nom, les cartes et les 27 entrées de boosters.
- `021adfc4` remplit les tuiles et la carte BG2. Les tests vérifient les
  neuf lignes des dispositions à deux, trois et quatre choix, les neuf
  zones tactiles EUR, les flèches, la confirmation et l’annulation.
- `021ae2cc` prépare la ligne sélectionnée. Le test de `021b3544` vérifie
  16 sprites par moteur avec deux décalages de tuiles OBJ distincts.
  Les sélecteurs vidéo sont communs. Le pointeur de dessin et la source
  sont élargis dans une structure propre à cette fenêtre.
- Le test de saisie directe positionne le sélecteur en phase 4. Un autre
  essai exécute les commandes 9, 10 et 11 depuis le PC 67 avec la boucle
  `021ae95c` en mode 0. Le rappel `021ad660` est sélectionné directement
  dans ce test selon le pointeur observé en RAM. Le mode 1 reste refusé.
  Les commandes attendent la phase 8 avant de lire le résultat. Le test
  confirme à 11760 ou 11777 et la VM reprend à 11805 ou 11822.
- Les trois fonds et les deux couches testées utilisent la relocalisation
  d’origine `0201da1c`. La requête limite la copie à 32 octets de palette.
  Les deux animations du curseur et les huit animations des boutons ont
  des emplacements natifs distincts. Le banc charge et libère les banques
  trois fois, sans reproduire les attentes de lecture de la cartouche.
- Le parcours normal exécute maintenant la commande 9 en mode 0.
  Les tests isolés ne prouvent pas la parité visuelle de la composition
  des deux écrans. Voir les résultats du parcours complet ci-dessous.

Pour rejouer la référence des deux branches et comparer le mouvement du
curseur avec les deux exécutables isolés, utiliser le même cœur que pour le titre.

```sh
make choice-reference ROM="$ROM"
```

Le second essai ajoute uniquement Bas à 11710. Le test vérifie le rappel
à +0x1a4, les étapes de fenêtre, la sélection, le compteur de script
(79 ou 105 à 11806) et le SHA256 des deux écrans de 11672 à 11804.
Ces empreintes concernent uniquement la référence. Le test compare
également la position verticale et le compteur d’interpolation du curseur
natif à la RAM indépendante pour les 19 images de 11709 à 11727.

Après génération des deux caches indépendants par `choice-reference`,
on peut rejouer les entrées au point d’entrée du jeu. Remplacer
`build/native` par `build/checked-native` ou `build/win64/gx.exe` pour
les autres exécutables.

```sh
python3 -B tests/choice_route.py build/native 0 0 --report
python3 -B tests/choice_route.py build/native 1 0 --report
python3 -B tests/choice_route.py build/native 1 17
```

Sans `--report`, un écart de pixels ou d’état fait échouer la comparaison.
Le dernier essai vérifie seulement le décalage du script de 17 images.
Les deux branches atteignent les bons PC. Sur les 133 images contrôlées
de chaque branche, toutes diffèrent. À 11672, 0 pixel en haut et 4 588 en
bas diffèrent sur la première branche, contre 48 270 avant le chargement
du fond BGDT. Le défilement vient de `021ccf8c`, `021cca04` et
`Bg_SetScroll`. Les objets de carte et le mélange des plans restent incomplets. À 11673, première divergence
d’état mesurée, la fenêtre native est en phase 3 et la référence en phase 2.

`python3 -B tests/structure_reference.py "$ROM"` relève les états de
déplacement et de caméra sur la première branche sans stocker de nouvelles
captures d’écran. Sans argument, la commande relit le relevé privé et
vérifie son empreinte. À 11672 la caméra est à (0,222). Les deux versions
passent aux PC 142, 144, 146 à 12613, 12614, 12615. À 12631 le jeu DS
revient à la vue de l’île et le port signale la vue manquante.

## Premier duel, compilation par lots

### Résolution transitive

`make duel-closure` reconstruit le lot puis teste deux liaisons itératives.
Le script croise `symbols.txt`, les plages de `delinks.txt` et les références de
`relocs.txt` par module EUR. Il compile des unités C entières inchangées,
contrôle les exports COFF et compare à chaque passe les imports calculés
aux diagnostics de LLD. Il réserve les fonctions du runtime hôte et écarte
les conflits de fournisseurs. Pour un autre overlay, passer son dossier
`--root ../src/overlayNNN` à `duel_audit.py --closure`, avec son propre
`--out` et ses fournisseurs `--support`.

Dans `build/duel-win64/`, les deux relevés partent des 212 imports du lot
après les cinq résolutions manuelles de 7ee1f5d40. Ils atteignent un point
fixe en neuf passes chacun.

| Dossier | Unités ajoutées | Imports initiaux résolus | Résolutions cumulées | Imports restants, dépendances incluses |
| --- | ---: | ---: | ---: | ---: |
| closure | 612 | 115 | 622 | 264 |
| closure-platform | 403 | 85 | 413 | 248 |

La seconde passe réserve aussi les noms exportés par `build/native`.
67 noms doivent être examinés avant de réutiliser ces fournisseurs. Par
exemple, `0201d47c` initialise un descripteur DS de 40 octets chez
`0229d820`. Le descripteur natif à pointeur élargi dépasserait ce tampon.
192 des 403 unités ajoutées ne présentent aucun risque détecté par ce
relevé heuristique. Les 1 084 appels suspects sur 11 897 incluent les
retours de pointeurs, dont les 24 utilisateurs de `0202b100`.

Consulter `owners.tsv`, `resolved.tsv`, `remaining.tsv`, `units.json`,
`abi.tsv`, `link-N.log` et `summary.json` dans chaque dossier. Une
relocalisation de chargement peut être légitime. Ces essais ne valident
ni les conventions d’appel ni le comportement. Aucune unité ajoutée
automatiquement ne rejoint l’exécutable du jeu. Les deux liaisons finales
échouent encore. `python3 -B tests/closure.py` revérifie les comptes.

### Mesure directe


Depuis `native` après préparation, avec GNU binutils, Zig et Wine configurés
comme ci-dessus. Les rapports restent dans `build/`. La cible d’inventaire
termine quand le diagnostic de liaison a été enregistré, même si des symboles
manquent. Vérifier `link_exit` et `link.log` avant de conclure.

```sh
make duel-audit
make duel-abi
make duel-units duel-units-wine duel-icons
make duel-text ROM="$ROM"
make duel-combined
head -10 build/duel-win64/resolved.tsv | cut -f1-3
head -10 build/duel-win64/imports.tsv | cut -f1-3
cat build/duel-win64/summary.json
```

- `duel-audit` compile chaque fichier C entier et inchangé de l’overlay 2 en
  COFF x64 et ajoute les fournisseurs de `duel_common.mk` au test de liaison
  LLD sans point d’entrée ni bibliothèques système. Les dépendances du
  runtime incluent donc le protecteur de pile et memset. Les deux C++ sont
  hors mesure. Les neuf fichiers assembleur sont des données, dont deux BSS.
  `duel_storage.py` vérifie les offsets et génère 140 symboles contigus
  dans leurs fragments respectifs. Les tables restantes demandent encore
  une adaptation des adresses, notamment les entrées de huit octets de
  `022cad38` lues par `022536e8`. Aucun code ARM exécuté.
- 3 734 objets sur 3 787 et 3 709 fonctions globales. 3 188 unités sans
  diagnostic ni adresse littérale repérée. Sur les 53 échecs, 46 concernent
  les pointeurs ou largeurs, 7 l’ABI, 6 les déclarations de données et
  1 le SDK/runtime, catégories cumulables. 422 succès conservent des
  avertissements de pointeurs ou de largeur.
- 2 590 objets utilisent directement au moins un des 484 symboles fournis.
  Aucun doublon global. Sur les 3 722 objets du lot précédent, la liaison
  est passée de 476 à 214 imports manquants. Les dix unités supplémentaires
  ont porté ce nombre à 238, puis les primitives partagées l’ont réduit à
  220. L’ajout de deux unités a porté le total à 221. Le partage de
  `0201d5c0` entre la carte et les appelants `0229a19c` et `022b303c`
  a ramené ce nombre à 220. Les accesseurs de blocs BGDT et OBJD et
  le transfert `0208f920` ont ramené ce total à 217 imports. Les registres de script et le prédicat de carte `0202e258` le réduisent à 212
  (91 fonctions principales, 55 données, 37 fonctions d’overlay,
  2 SDK et 27 runtime/autres). Le test vérifie les 98 restrictions de
  `0202b9b0` et la palette `020b4728`. Les 24 utilisateurs de `0202b100`
  doivent encore être contrôlés pour les retours de pointeurs sur x64. Voir `imports.tsv` et `resolved.tsv`.
- `duel-icons` exerce les quatre unités `022aaf38`, `022aaf8c`,
  `022aafe4` et `022ab038` avec les fichiers EUR. Seule la première
  demande de corriger la déclaration du pointeur renvoyé par `02006c0c`.
  Les 60 transferts vers BG0 secondaire sont contrôlés octet par octet,
  ainsi que les sélections répétées et nulles. Les scénarios couvrent
  les attributs 1 à 6 et les types 8 à 28 du sélecteur mixte. La valeur
  7 donnerait un indice négatif dans le C actuel et reste à examiner.
  Les autres appelants de `0201d738` ne sont pas validés par cet essai.
- Le titre et le duel utilisent le même échantillonneur `02005f2c` et les
  accesseurs d’origine. Le test de liste `022a1890` distingue point initial,
  déplacement, relâchement et second appui au même endroit. Le prototype
  guidé garde son ancien traitement des entrées. Les registres de luminosité
  utilisent la routine Nitro d’origine. Les tampons ont un alignement de
  16 octets pour les lectures vectorielles du PE.
- `matrix22.c` porte la rotation et l’échelle. `affine.c` contient directement
  la fonction Nitro adaptée aux pointeurs natifs et à l’arithmétique 32 bits.
  Tests sur mémoire hôte et registres BG. Les appels qui
  tronquent encore une adresse (dont `022a51e0`) et le rendu affine des
  pixels restent à traiter. Une résolution de symbole ne valide pas son ABI.
- `abi.tsv` rapproche les prototypes explicites des définitions pour les
  imports observés par nm. Il repère 944 couples suspects sur 10 174
  analysés, dont 109 pour `0229ade0`. Heuristique limitée au nombre
  d’arguments et à certaines conversions entier/pointeur. Les types de
  retour, structures, alias, macros et appels indirects restent à vérifier.
- `duel-abi` mesure séparément les copies adaptées dans `build/duel-abi`.
  Le répartiteur reçoit quatre arguments et conserve ses trois mots
  32 bits locaux. Le texte de la commande 49 transite par un intptr_t
  jusqu’à la frontière de `0229f9a4`, dont le consommateur reste à adapter.
  Les listes de deck et d’extra deck transmettent l’adresse de la carte.
  Les 142 unités adaptées compilent, 27 avec alertes de pointeur.
  Aucun écart repéré sur les 180 couples internes examinés. Dans
  `0227352c`, le quatrième argument de la commande 40 est le résultat de
  sélection. En EUR, l’instruction à 0227361c charge r3 depuis +d60,
  puis 02273624 écrit sa partie basse sans changer r3 avant 02273634.
- `duel-text` compile 34 unités, dont les 26 appelants de `0202b100`,
  dont 20 unités avec alertes de largeur. Sous UBSan
  et Wine, les formateurs lisent 596 entrées DLG et effectuent 170 240
  substitutions (56 chaînes françaises et 3 040 identifiants).
  Les essais de localisation comparent les adresses pour les deux camps
  dans 11 emplacements et cinq listes. Les statistiques utilisent 53 clés.
- `duel-combined` superpose les deux lots au corpus sans modifier les
  sources DS. Il compile 3 742 unités sur 3 787 dont 171 adaptées.
  Les 206 imports directs comprennent 90 fonctions principales, 55 données,
  32 fonctions d’overlay, 2 SDK et 27 autres. Neuf liaisons successives
  ajoutent 402 unités et résolvent 84 imports initiaux. Il reste 243
  imports avec les dépendances transitives et 939 appels suspects selon l’analyse ABI sur
  11 939. Le contrôle des retours de noms ne relève plus de troncature.
  Dix déclarations de retour de `021b9b64` restent à corriger hors du lot.
  Voir `build/duel-combined/closure-platform/`. Le jeu ne lance pas le duel.
- `duel-units` et sa variante Wine contrôlent les 3 040 identifiants,
  1 460 lignes de propriétés, deux joueurs, listes, sprites, palettes,
  transferts et mélange. Un observateur de test reçoit une adresse au-dessus
  de 4 Gio depuis trois appelants. Il est exclu du jeu et du test de liaison.
  Le répartiteur complet est compilé séparément, sans exécution de son rendu.

Les accès MI, OAM, registres de mélange et tables de cartes sont partagés.
Les accesseurs BG couvrent le mode texte. La réaffectation dynamique des
banques VRAM et la couverture complète des palettes étendues restent à faire. Le contexte des cartes
élargit les pointeurs et douze unités principales rétablissent explicitement
le passage de l’identifiant dans r0. Ces adaptations sont propres à l’ABI
du jeu. Le duel complet reste inaccessible depuis la partie normale.

Relancer `make resources` avant les tests du duel. Le paquet privé
`build/duel-records.bin` contient uniquement des données sans relocalisation.
`duel_data.py` lit les limites des sections et des symboles EUR, exclut les
plages déjà fournies en C et celles qui contiennent des pointeurs à adapter.
Le chargement vérifie taille et CRC avant de publier les données. Le test
rejette aussi un autre paquet. Les fonctions originales `0223b3cc` et
`022b84c0` effectuent 96 recherches et 15 calculs de position. Les deux
vues de paires `022ccd22` et `022ccd24` conservent leur écart de deux octets.
Le lot ajoute aussi 50 unités C entières du programme principal. La liaison
reste bloquée notamment par les appels de tas, les données globales et les
tables de rappels. Les diagnostics du lot sont indépendants des tests du jeu.

## Prototype séparé

`make prototype` produit `build/prototype/gx-prototype.exe`. Les commandes
`make test` et `make checked` concernent ce prototype. Son itinéraire guidé
atteint le chapitre 44 avec de nombreuses simplifications. Ses menus et ses
règles provisoires sont exclus de la cible principale. Les commandes et
limites ci-dessous concernent uniquement cet exécutable expérimental.

- Passer l’intro avec A ou B, puis attendre la fin du flash. A valide le
  menu et fait avancer les dialogues. Le clavier de nom accepte la frappe
  directe et le clic. Le choix du visage et des cheveux utilise les flèches
  affichées. Valider OK puis OUI.
- Dans la chambre, sélectionner un objet avec les flèches et A ou cliquer
  dessus. Le lit propose une sauvegarde dans `gx.pc-save` à côté du PE.
  Cette sauvegarde privée au format GXP1 mémorise le personnage et l’état
  de la chambre. Elle ne modifie aucun fichier DS. La commande Continuer
  apparaît au prochain démarrage. Une nouvelle partie conserve l’ancienne
  sauvegarde jusqu’au prochain enregistrement explicite.
- La porte propose l’Académie et le duel libre. Choisir « Visiter les dortoirs »
  pour enchaîner les six scripts suivants et atteindre la partie 10 du chapitre 2.
  Choisir ensuite « Aller en cours » à la porte pour rencontrer Jaden.
  À partir de la fin du chapitre 3, choisir « Continuer le scenario ».
  Chaque fin de chapitre ramène à la chambre où le lit permet de sauvegarder.
  Une défaite obligatoire à rattraper ramène au dernier chapitre terminé.
  Le bouton de la porte permet alors de rejouer le chapitre perdu.
  L’Académie propose trois aperçus. L’ordinateur ouvre aussi le duel local.
  Le disque ouvre la liste des cartes. B permet de revenir.
- En duel, gauche et droite parcourent la main, A joue la carte, haut
  prépare l’attaque, droite choisit la cible, A confirme, bas termine le
  tour. B annule le ciblage ou abandonne le duel. Le duel libre utilise SS0101.
  Le premier tour interdit les attaques. Les sacrifices et l’attaquant sont
  choisis automatiquement. Aucune récompense de campagne n’est attribuée.

### Contrôles du prototype sur Fedora

```sh
export WINEPREFIX="$PWD/build/wine-test" WINEDLLOVERRIDES='mscoree,mshtml='
for test in scripts keys touch new-game alternate resume-test duel-test visit visit-alt class class-alt guided guided-save smoke; do
    wine build/prototype/gx-prototype.exe "--$test" || exit 1
done
```

Le test `--scripts` parcourt chaque script deux fois avec des réponses différentes.
Les tests `--guided` et `--guided-save` jouent depuis le titre via les
entrées de `game_tick`. Le pilote choisit ses actions selon l’état des cartes.
Il refuse ou accepte la sauvegarde finale, respectivement. Le second test
relit aussi cette sauvegarde en passant par Continuer. Les tests de sauvegarde
utilisent un répertoire temporaire distinct. Les autres choix et les branches
de défaite ne sont pas tous couverts.

Le test smoke ouvre la fenêtre silencieuse et injecte des événements Win32
jusqu’au premier affichage du deck. Les autres contrôles passent par le
point d’entrée du jeu sans fenêtre. Ils vérifient les deux chemins du titre,
les choix du scénario, le nom, les titres et les 40 cartes, la reprise et
le rejet d’un fichier altéré. Le test de duel joue 32 parties à graines
fixées et contrôle les 80 exemplaires de cartes à chaque tour.
Les empreintes du titre sont des références locales. L’exécution sur une
machine Windows, le son audible et la comparaison avec la console restent
à vérifier.

### Limites du prototype

- Le PE appelle directement le C compilé en x86-64. Aucun processeur DS
  n’est simulé. `platform.h` sépare le rendu et les entrées de Win32. Le
  programme utilise GDI, QueryPerformanceCounter à 60 images/s et PlaySound.
- `prepare.py` et les lecteurs spécialisés vérifient la ROM puis préparent
  les ressources locales. Les images des cartes sont décodées par blocs
  4 × 4 lors du rendu. Les menus et les transitions restent approximatifs.
  La musique après l’intro et les effets sonores manquent.
- `extract.py` reprend des sections de C EUR pour les overlays 18, 14 et 12.
  Ses délimiteurs dépendent du commit 0b004dd12. Le point d’entrée passe
  directement au titre. Le clavier, le stockage et le passage entre les
  scènes sont adaptés. Le fichier `story.py` indexe 317 scripts BYSC.
  `bysc.py` adapte la boucle C de l’overlay 0 avec des contrôles de limites.
  `route.c` propose un enchaînement déduit des dialogues et des variantes
  de résultat, sans vérifier les conditions de déclenchement DS. Une partie des commandes graphiques, sonores et de
  progression reste ignorée. La carte, l’emploi du temps, le magasin, le
  PDA complet et les fonctions réseau restent à intégrer.
- `engine.c`, `queue.inc` et `duel_build.py` adaptent les structures et
  les appels de l’overlay 2. La file prend en charge les commandes 1, 2,
  4 et 85. La boucle des phases, les combats et l’IA sont provisoires.
  Le mode attaque, les sacrifices et quelques effets sont disponibles.
  Les positions défensives, les chaînes, les pièges, la majorité des effets,
  les fusions et les règles de fin de tour restent incomplets. Chaque adversaire
  utilise le premier deck SS de 40 cartes disponible pour son identifiant.
  Le personnage 95 reprend celui du 58. Les decks supplémentaires sont ignorés.
