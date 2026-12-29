# Interruptions et rattrapage du solo EUR

Base 8c7a25c09. [39 observations des traces existantes](solo-clock.csv)
et [empreintes des exécutables](solo-clock.sha256). Les quatre séquences
sont extraites des relevés g085 et puzzle de la passe précédente.

## Compteur partagé

VBlank_HandleInterrupt pose le bit 0 de interruptFlags et incrémente
SharedState.vblanks avant les rappels. Main_RunLoop consomme ce nombre,
efface les indications, calcule extraFrames = nombre − 1, augmente le temps
joué du nombre d’interruptions et avance le compteur d’une unité.
Ov002_RunDuelFrame effectue au plus quatre mises à jour supplémentaires.
Chaque mise à jour supplémentaire relit les commandes et avance le compteur.
Le dessin et l’échange de tampons interviennent une fois après ces étapes.

Le port accumulait les interruptions dans une variable privée. Un rappel
ne voyait ni le bit ni le compteur et la remise à zéro de vblanks à la
fin de Ov002_StartDuelScene n’affectait pas cette variable. Le nouveau
test échouait dès le premier rappel avec la bibliothèque de 8c7a25c09.
pc_vblank et pc_finish_vblank_wait emploient désormais les champs du C
d’origine. Le test vérifie aussi la conservation des autres bits avant
consommation, la remise à zéro et des groupes de 4, 2 et 1 interruptions.

Task_RunQueues transfère les demandes en attente, parcourt les douze
files autorisées par le masque puis traite les retraits. Dans les sources C
EUR examinées, les appels de Task_ScheduleNode trouvés concernent la liaison
et le Wi-Fi. Aucun producteur solo identifié ne permet d’attribuer les
épisodes observés à cette file. Cette inspection ne prouve pas l’absence
de tout appel indirect. Aucune exécution réseau.

## Mesure autonome et diagnostic séparé

Linux et Win64 sous Wine hors réseau passent review-blank et visual-units,
dont 256 groupes d’interruptions, 16 masques de publication et les tests
de routage des deux écrans. Les parcours g085 (5050 images), éditeur
(1948) et courrier (1580) ont conservé toutes les empreintes des deux
écrans, les journaux et les sauvegardes de 8c7a25c09 par cible. Même
bilan de 3600 paires exactes sur 5250 appariées dans les intervalles
précédemment mesurés. Aucun gain ni perte de paire ou de pixel en mode
autonome sur cet échantillon. Le lancement silencieux gx-duel.exe --play
a fermé normalement après 1692 images, 4 scènes et zéro écart de commande.
Pas de Windows physique ou de nouvelle capture EUR.

Pour le diagnostic Linux seul, le banc appelle pc_vblank pour les
interruptions supplémentaires déjà relevées, avant l’attente ordinaire de
pc_finish_tick. Il lit le compteur réel après pc_duel_step, vérifie que les
masques des mises à jour groupées sont identiques et compare l’écran visible
au même compteur. Il ne modifie ni les données de sauvegarde, ni la matrice,
ni le compteur. Le programme distribué ne reçoit aucune trace.

À 4505 il y a trois interruptions supplémentaires, à 4509 et 4823 une
chacune. Le premier groupe fait avancer les mises à jour jusqu’à 4509
alors que la texture est encore en chargement. Le transfert s’achève à
4510. À 4670, la translation U du lot soumis vaut 33554432, ce qui
correspond à l’indice 4 au lieu de 5. À 4825 il faut distinguer le nouveau
lot de l’image encore visible. Le rattrapage change le nombre de dessins
effectivement publiés.

| Compteur | Pixels différents en autonome haut / bas | Diagnostic avec interruptions haut / bas |
|---|---:|---:|
| 4670 | 11280 / 0 | 6802 / 0 |
| 4825 | 11885 / 13341 | 7755 / 0 |

Ce sont deux observations conditionnelles sur les captures déjà disponibles.
Aucune des deux paires n’est entièrement exacte.

Au puzzle une interruption supplémentaire à 12040 groupe les mises à
jour 12041 et 12042. Tour 9, phase 3, LP 1500/0. À 12042 les empreintes
visibles des deux écrans correspondent à la publication autonome de 12041
alors que la nouvelle liste a déjà la lumière de victoire. Aucune image
EUR brute disponible pour chiffrer cette nouvelle paire. À 12043 les
empreintes sont redevenues celles de 12043 en autonome. Le désaccord
de 41070 / 251 pixels persiste donc à cette seconde image. Aucun score
n’est recalé sur un compteur voisin.

## Ce qui peut piloter le jeu natif

Les champs relevés décrivent correctement le temps déjà écoulé. Ils ne
prédisent pas combien d’interruptions vont tomber pendant la prochaine mise
à jour. Sur les dix observations du puzzle entre 12035 et 12047 ayant la
tête 137, file vide et les cinq champs de contrôle à zéro, neuf sont suivies
d’une attente nulle et une d’une attente de un. Même ambiguïté à tête 55
sur g085 à 4823. La matrice et la file de transferts ne suffisent donc pas
à expliquer la décision. Les traces ne distinguent pas les durées des accès
aux fichiers, du travail en scène et des interruptions intermédiaires.

La boucle Win64 recale son échéance quand elle prend du retard. Elle émet
un VBlank par dessin ordinaire, en plus des attentes explicites. Une piste
native consiste à compter les échéances d’une horloge monotone pendant les
mises à jour et à livrer les interruptions à des points sûrs, en déduisant
celles des attentes explicites. Il faudrait vérifier les lectures d’entrée,
la consommation audio et le temps de sauvegarde sur machine rapide et lente
avant d’activer ce mode. Il reproduirait les retards réels de la machine,
sans garantir ceux de la DS. Pour comparer à l’oracle, conserver séparément
le rejeu des seuls événements temporels enregistrés et les résultats en
cadence autonome. Aucun profil de retard par scène n’a été introduit.
