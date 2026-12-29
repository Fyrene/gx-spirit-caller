# Transferts vidéo et publication des écrans EUR

Base 462c68de4, après les mesures de aae2f8428. Même oracle, mêmes entrées
et mêmes critères d’appariement que dans [le bilan visuel](solo-visual.md).
Les mesures précédentes des [lumières et matrices](solo-light.md) distinguent
les commandes de texture des écrans publiés.

## Contrat observé

Main_RunLoop lit une demande avant d’attendre le VBlank. Au réveil, il
consomme les interruptions écoulées, fixe extraFrames, incrémente le compteur
puis traite les déplacements de VRAM. En temps normal il commence chaque
opération entre les lignes 191 et 207 incluses, dans l’ordre suivant.

1. TextureVram_ProcessUpload, avec décrément du nombre d’entrées du propriétaire
   et fin du chargement à la dernière entrée.
2. Object3d_UploadAdjustedPalette si la file précédente ne progresse pas.
3. LoadQueue_Run(2) pour une copie prête.

Une opération commencée va jusqu’au bout. GX_EndLoadTex attend le DMA.
Le rappel poll est nul dans les observations solo. En mode finishLoads,
le jeu ignore la fenêtre de balayage, ajoute LoadQueue_Run(1) en dernière
priorité, puis efface la demande. Ce chemin manquait au port.

Les [121 observations](solo-cadence-vblanks.csv) incluent les répétitions.
Après retro_run, lecture de SharedState à 0x021040ac, de la tête et du
nombre d’entrées à 0x0218cbc8 + 0x3140, puis des huit premières demandes
au maximum (0 pour une texture, 1 pour une palette). Pour l’éditeur, les
indices de la file de lectures sont à 0x02197434 + 0x3474. Les compteurs
de VBlank du fichier sont propres à chaque parcours. Les mesures ne
donnent pas la ligne de début de chaque DMA.

## Correction et limite de précision

La file du port était entièrement consommée à chaque tour. Sur g085,
les quatre groupes comprenant trois blocs de 16384 octets et une palette
laissent deux demandes en attente à 3704, 3744, 4466 et 4506 sur EUR.
Même constat à 6797 dans le puzzle. À 6408 dans la boutique, les 18
petites entrées tiennent dans la même fenêtre. Un quota de deux opérations
est donc incompatible avec les mesures.

Le port compte désormais les octets effectivement copiés par la file de
textures et palettes. Réutilisations et annulations ne sont pas facturées.
Le port cesse d’engager des copies dès que deux blocs complets ont été
transférés en volume cumulé (32768 octets). C’est un modèle empirique
de saturation pour les gros transferts, pas une constante matérielle DS.
Le franchissement de cette limite ne découpe pas un transfert. Il n’y a
ni attente artificielle, ni décalage d’entrée, ni injection de matrice.
Le traitement de finishLoads reprend directement les priorités du C EUR.

La quantité seule ne prédit pas chaque interruption. Une première estimation
à 22912 octets, basée sur le chargement à 3271, a été écartée. Les mêmes
huit tailles à 7264, 9068 et 9915 dans le puzzle totalisent 25664 octets.
EUR en retire respectivement huit, sept et huit à la première observation
suivante. La réutilisation éventuelle, les déplacements, les coûts CPU et
les autres requêtes ne sont pas déductibles des tailles seules. Les fins
de fenêtres plus précoces restent inexactes, notamment au démarrage.

À 4506 le nouveau port conserve les deux demandes attendues mais les
termine à 4507. EUR les conserve encore à 4509 et a fini à 4510. Trois
interruptions supplémentaires sont visibles à 4505. Ov002_RunDuelFrame
rattrape les mises à jour avant le prochain dessin, alors que la texture
est encore en chargement. La courbe de matrice reste donc en avance sur
PC. À 4670 et 4825 le haut garde 11280 et 11885 pixels différents.
L’absence de simulation du temps CPU empêche de déduire le bon nombre
de VBlanks supplémentaires. Introduire systématiquement trois tours
supplémentaires contredirait entre autres la mesure à 4465.

## Publication et victoire

Le port publie ensemble les deux écrans et leur routage au VBlank.
La file EUR du puzzle reste vide, tête 137, de 12035 à 12047.
Le compteur 12040 apparaît deux fois puis passe à 12042, extraFrames
vaut un. Le changement de lumière est déjà publié sur PC à 12042
alors que la dernière liste EUR terminée conserve les anciennes valeurs.
Les directions concordent à nouveau à 12043. Le correctif ne modifie
ni ces deux hauts (40051 et 41070 pixels différents) ni les deux bas
(246 et 251). Il n’y a pas de preuve qu’une modification de la file
de textures puisse y remédier. Aucun décalage d’écran n’est appliqué.

L’éditeur envoie finishLoads à l’ouverture. À 1199, la tête des lectures
avance de 1 à 18 pendant le même compteur EUR. À 1568 le compteur reste
figé cinq observations. À 1569 la file est à 31 sur 32, puis 32 sur 32
à 1570. Le port publie le nouveau haut trop tôt à 1570. L’ancienne paire
exacte y perd 10979 pixels en haut. Ce recul est conservé dans les scores.

## Vérification

Les [21 intervalles](solo-cadence-scenes.csv) contiennent 19045 compteurs.
Le banc retient 18588 paires. Les 220 absences, 234 répétitions et
3 autres exclusions ne contribuent pas aux totaux. Chaque pixel différent
compte sur 49152 par écran. Les gains et pertes portent sur les deux
écrans exacts ensemble. Les colonnes better et worse comparent la somme
des écarts des deux écrans.

| Famille | Comparables | Paires exactes avant → après | Améliorées | Dégradées |
|---|---:|---:|---:|---:|
| g085 avec accès | 4173 | 2547 → 2547 | 55 | 1 |
| Puzzle avec accès | 11998 | 5877 → 5877 | 1303 | 58 |
| Éditeur | 741 | 710 → 717 | 22 | 3 |
| Boutique | 833 | 447 → 447 | 0 | 0 |
| Leçon | 507 | 506 → 506 | 0 | 0 |
| Courrier | 336 | 336 → 336 | 0 | 0 |

Huit nouvelles paires exactes et une perdue. Haut de 189549578 à
187357378 pixels différents cumulés, bas de 13211165 à 13183148.
Les trois intervalles plateau, invocation et retour donnent 47 améliorations
et un recul d’un pixel à 4522 sur 681 paires. Aucun plateau entièrement
exact. Les 58 reculs du puzzle incluent 962 pixels à 11744.

Les [mesures PC](solo-cadence-pc.csv) donnent par tour le nombre
d’opérations et les octets copiés par la file des textures et palettes.
Les copies génériques ne sont pas incluses dans cette colonne. Le relevé
vient du binaire instrumenté. Les empreintes des deux écrans du binaire
final concordent avec ce relevé visuel sur les deux parcours de duel.
Les [empreintes de compilation](solo-cadence.sha256) identifient les
exécutables finaux.

Les témoins synthétiques de visual-units vérifient le maintien des
références d’un objet, sa libération après copie de la dernière palette,
la priorité de finishLoads, une série de 18 petites palettes, les deux
routages LCD et deux VBlanks entre mises à jour. Succès sur les deux cibles.

Les deux écrans, journaux et supports de sortie concordent entre Linux
et Win64 sous Wine hors réseau sur six parcours (5050, 13050, 1948,
7078, 6750 et 1580 images, dans l’ordre du tableau), soit 35456 images
par cible avec les préfixes. La comparaison EUR s’arrête à 12934 images
pour le puzzle comme à 462c68de4. Le test natif continue jusqu’à 13050
pour fermer après la transition. Les références EUR existantes de la
boutique, du courrier et de la leçon sont conservées après vérification
de l’identité de toutes les empreintes des deux écrans. Les parcours
modifiés ont fait l’objet d’une comparaison en mémoire sans capture vidéo
sur disque. Les événements natifs restent identiques aux préfixes de
462c68de4.

Le lancement silencieux gx-duel.exe --play avec la sauvegarde de victoire
du puzzle se termine normalement après 1692 images, 4 scènes et aucun
écart de commande. Les pixels de la fenêtre et Windows physique restent
hors de cette mesure.

À 13050 la résolution est acquise en mémoire et le support est encore celui
du départ. Un contrôle séparé sans sortie vidéo va jusqu’à 17420 pour
couvrir l’écriture et le retour au dortoir. Les journaux complets de chaque
cible sont identiques octet par octet à leurs témoins de 462c68de4. Le SHA-256
du support final sur les deux cibles et sur la référence précédente est
`246965c8270bb715673df0a9291dca2175c57d1fd77961c9b14dd7ff950a0a10`.
