# Éclairage et matrices animées du solo EUR

Suite de [la comparaison aae2f8428](solo-visual.md), mêmes supports, entrées,
cœur DeSmuME 2015 et critères RGB555. [Empreintes des exécutables](solo-light.sha256).
La comparaison porte sur les tampons internes et non sur la fenêtre agrandie.

## Première divergence isolée

Sur le duel g085, aux compteurs 4199, 4200, 4448, 4670 et 4825, lecture
de l’état graphique par retro_serialize après retro_run. Les blocs 90 et
91 du cœur local donnent les commandes GFCM/GFPM, la fin de file GFTA,
les lumières GLDI et les vecteurs transformés. Les commandes du dernier
intervalle terminé par SWAP_BUFFERS sont comparées aux listes du port
avant rastérisation. Le compteur natif de rendu précède de un celui de
l’écran publié. Aucun recalage par similitude des pixels.

* Les séquences de paramètres des normales, UV, positions et débuts/fins
  de primitives concordent en ordre (3 × 7579 + 2 × 7437). Les opérations
  de multiplication, échelle et translation 0x19–0x1c concordent aussi.
* Sur 463 débuts de primitives, mêmes attributs de polygone, texture,
  palette, diffuse/ambiante, spéculaire/émission, et projection. La
  géométrie décodée dans la liste en construction est partielle. Pour
  20, 92, 80, 48 et 0 références de sommets disponibles, les positions
  homogènes, UV et couleurs ramenées sur cinq bits concordent sur le
  préfixe. Cette observation ne vérifie pas toutes les normales éclairées
  ni l’ordre final des fragments superposés.
* À 4200, la première lumière brute vaut (2360, −2368, 2360) en unités
  de 1/4096. Le port l’utilisait directement face à une normale déjà
  transformée. La direction EUR vaut (2360, −3151, 1119). Le produit
  par la matrice des directions au moment de LIGHT_VECTOR restitue
  les 60 composantes des directions. La soustraction du vecteur de vue
  (0, 0, 4096) puis la normalisation à longueur quantifiée sur six bits
  fractionnaires restituent aussi les 60 composantes des demi-vecteurs.
  Voir [les 20 observations](solo-light-vectors.csv). La première colonne
  de registre exclut le sélecteur. Les témoins utilisent deux orientations.
* Script_ApplyLights garde les registres bruts, calcule les deux vecteurs
  en espace caméra et submit les copie dans le lot. shade utilise ces
  instantanés. Les changements de matrices du modèle ne tournent plus la
  lumière. Aucun changement de règle, de caméra, de texture ni de cadence.

## Mesures

| Compteur | Écarts haut avant | Après | Écarts bas inchangés |
|---:|---:|---:|---:|
| 4199 | 7121 | 5752 | 0 |
| 4200 | 7031 | 5663 | 0 |
| 4448 | 5908 | 4615 | 0 |
| 4670 | 13184 | 11280 | 0 |
| 4825 | 13785 | 11885 | 13341 |

Sur 734 compteurs plateau, invocation et retour, 681 appariés améliorés
sur 681. Le haut passe de 9 095 727 à 7 242 675 pixels différents
cumulés. Le bas reste exact sur 644 paires. Aucun plateau exact.

[Les 21 intervalles](solo-light-scenes.csv) contiennent 18 588 paires,
220 compteurs absents, 234 répétés et 3 autres exclusions. Le haut passe
de 248 567 089 à 189 549 578 pixels différents, le bas reste à 13 211 165.
Les 10 423 paires exactes restent exactes, aucune nouvelle paire exacte.
Sur le haut, 7118 améliorations et 116 dégradations face à aae2f8428
(1 en ouverture de duel, 108 dans le puzzle et 7 en boutique).
Parmi les 5873 dégradations du lot antérieur, 312 seulement sont dans
cette sélection. 253 sont revenues au niveau antérieur aux premières
corrections ou mieux, dont les 26 de l’invocation. Les 5561 autres ne
sont pas réévaluées. Les mesures ne sont pas extrapolées au jeu entier.

## Limite de publication et de transfert

Lors de trois chargements, TextureVram_ProcessUpload vide quatre entrées
en un tour natif. La file EUR à 0x0218cbc8 en conserve deux. Les mots
sont lus aux VBlanks successifs, même lors d’un compteur répété.

| Objet | Vidage PC | Deux entrées restantes sur EUR | Vide sur EUR |
|---|---:|---|---:|
| 12 | 3744 | 3744, 3747 | 3748 |
| 11 | 4466 | 4466, 4468 | 4469 |
| 12 | 4506 | 4506, 4509 | 4510 |

À 4505 le dernier chargement contient trois blocs de 16384 octets et
une palette de 12096 octets. L’objet reste en chargement, ce qui bloque
Object3d_Update conformément au C original. Le premier tick de la courbe
arrive à 4510 sur EUR et à 4506 sur PC. À 4670 les indices horizontaux
sont 4 et 5, à 4825 ils sont 1 et 2. Les deux seules matrices de texture
différentes sur 463 sont précisément celles de ces dernières primitives.
En remplaçant uniquement la translation U par celle de la commande
EUR dans une copie de diagnostic antérieure au correctif, les différences
sur les pixels visibles de la surface passent de 3807 à 14 sur 3928 et
de 3689 à 14 sur 4008. Ce diagnostic ne participe pas aux scores.

Main_RunLoop réserve normalement les lignes 191 à 207 aux transferts
avec consultation du rappel poll. Le mode finishLoads a un chemin
distinct. pc_finish_tick vide la file sans compteur de lignes. La mesure
ne donne ni le coût général des transferts ni les instants d’interruption
du processeur. Fixer un quota de deux entrées ou retarder l’animation
d’un nombre constant de tours serait arbitraire. Le bas EUR à 3765 est
identique au bas PC de 3766, à 4213 à celui de 4212, à 4825 à ceux de
4823 et 4824. Aucun décalage global appliqué. Sur le plateau à 4200
des écarts persistent notamment sur les fragments d’alpha 9 et 3.
Le flux de commandes ne suffit pas à isoler la précision du mélange,
la couverture ou le test de profondeur. Aucun changement de ces calculs.

## Transition de victoire et validation

Le plus fort recul du puzzle est à 12042, avec 21 963 puis 40 051 pixels
différents en haut. À 12043 on passe de 31 656 à 41 070. Après le compteur
12040 répété et 12041 absent, le dernier SWAP_BUFFERS EUR à 12042 garde
les anciennes lumières. Le port publie déjà le nouveau groupe. Sept des
douze composantes divergent, dont la direction X de la deuxième lumière
(−2368 sur EUR, 2360 sur PC). À 12043, 12044 et 12045 les douze composantes
concordent. Cette observation explique un écart de phase à 12042.
Elle ne prouve pas l’origine de tous les pixels divergents à 12043.
Les deux images restent comptées. Le recul maximal en boutique est de
11 pixels, celui de l’ouverture du duel naturel de 89 pixels à 3765.

Les exécutables visual-units Linux et Win64 passent les contrôles de
rotation signée, normalisation, direction dégénérée et éclairage diffus
d’un quadrilatère synthétique, ainsi que les tests existants de textures,
grille et mosaïques. Le lot utilise solo_visual.replay et records avec
les préfixes des commandes de la passe précédente. Conserver un processus
distinct par lancement du cœur. Une deuxième initialisation dans le même
processus a échoué avant la première paire de l’éditeur.

| Parcours | Images comparées entre cibles | Préfixe avec oracle |
|---|---:|---:|
| g085 | 5050 | 5050 |
| Puzzle | 17420 | 12934 |
| Éditeur | 1948 | 1948 |
| Leçon | 6750 | 6750 |
| Courrier | 1580 | 1580 |
| Boutique | 7078 | 7078 |

Les préfixes incluent les écrans d’accès exclus des 21 intervalles.
Les empreintes des deux écrans concordent sur 39 826 images natives
par cible. Aucun changement de l’écran inférieur sur les 35 340 images
des préfixes face au port précédent. À l’arrêt artificiel à 12934,
pc_end_duel a signalé un échec sur les deux cibles après émission des
écrans. On conserve les mesures du préfixe, sans valider cette fermeture.
Le parcours initial de 17420 images a donc été mené à son terme sur
les deux cibles sans nouveau rejeu EUR. Empreintes identiques à celles
du préfixe, journaux concordants, sortie normale et sauvegarde conforme
à celle d’avant modification. Le lancement gx-duel.exe --play avec
GX_TEST_SFX=0 sous Wine hors réseau a validé 1692 images, 4 scènes,
0 écart de commande et la sauvegarde inchangée. Un lancement initial
sans cette option a quitté avant la première image. Pas de validation
audio, de Windows physique ou de console physique dans cette passe.
