# Annexes solo EUR après le lot audio 7c5ea552a

## Académie

Depuis le premier retour au dortoir t764, génération 1 (SHA-256
c8cfbdae35fbe65aa0a684221c85056d5e75ad5f5170b07f57f02dde6803afc2),
les commandes ordinaires de title-run donnent les résultats suivants
sur Linux et Win64 sous Wine hors réseau.

| Parcours | Images par cible | Joué | Résolu | Lu | DP | Rechargements croisés |
|---|---:|---:|---:|---:|---:|---:|
| Annulation avant confirmation | 6700 | 0 | 0 | 0 | 513 | support inchangé |
| Défaite puzzle 2 | 11332 | 4 | 0 | 0 | 513 | 2 |
| Leçon puis sauvegarde | 9372 | 0 | 0 | 8 | 513 | 2 |
| Victoire puzzle 2 | 16932 | 4 | 4 | 0 | 663 | 2 |

Chaque reprise dure 1200 images dans un processus neuf. Les deux copies
de chaque génération sauvegardée passent les CRC. Chaque paire de fichiers
natifs est identique. Le parcours court de lecture de 6700 images passe
également sur les deux cibles.

Au tour 9, la Fusion en Surcharge produit le monstre 6734 face au 4007
(image 8484). Après la carte 5162, les positions sont inversées (9920).
Le combat fait passer les LP adverses de 1400 à 0 à 11549. La DS EUR
sous DeSmuME 2015 donne la même image de fin des LP, les deux masques à
4 à 12445, puis les modes 8, 4 et 6 à 13822, 15102 et 15438.
Le bit 2 de puzzlesSolved commande le cercle de la liste dans
ov010_puzzles.c. Contrôle du drapeau et du retour à la liste, sans
comparaison pixel par pixel du cercle.

Le support natif de victoire a pour SHA-256
c3d96e24acf09b5def7fcc9b75ecac1f93ce1b37df932f260eda491ee2c680ae.
Les deux ports rechargent aussi le support DS et retrouvent les deux
masques à 4 et les 663 DP. Les champs 0x1868 à 0x18c3 et le solde
concordent. Les 35 octets divergents sur 6924 sont dans les mêmes zones
que pour la défaite documentée dans native/pc/README.md (temps, carte,
raretés des paquets). La version de distribution Win64 en mode --play
reprend le support Linux de victoire, atteint la carte et ferme après
1692 images, 4 scènes, 0 écart de commandes, support inchangé.

Depuis le répertoire de test contenant direct et les ressources locales,
dans le même environnement Wine isolé du réseau que la campagne, utiliser
un dossier de sortie relatif neuf et le chemin des tests dans PYTHONPATH.

```sh
python3 -B -m solo_extras "$ROM" "$SAVE" extras
python3 -B -m solo_extras "$ROM" "$SAVE" extras --verify --oracle "$ORACLE"
```

Le contrôle optionnel lit victory.ds.bin issu du rejeu de victory.input
sur le support t764 par le cœur EUR. Aucun support ou contenu de jeu
n’est joint. Le vérificateur a été exécuté sur les journaux et entrées
de cette passe. Les tests ne modifient aucune règle du jeu.

## Vestiaire, récompenses et conditions de victoire

Les générations de campagne proviennent du lot solo-campaign-0fa037.
Certains combats antérieurs y ont été accélérés. Les deux nouveaux
parcours depuis Continuer utilisent title-run sans accélération.
Ajouter `--campaign "$C"` aux commandes précédentes pour les inclure.
Les références facultatives se nomment spirit12.ds.bin et title9.ds.bin.

| Source | Parcours | Images par cible | Apparence après reprise | Octets différents de la DS |
|---|---|---:|---|---:|
| g021, esprit acquis entre g020 et g021 | Sélection de l’esprit 12, dortoir, sauvegarde g022 locale | 2200 | 52c08442 | 1 à 0x0 |
| g066, titre acquis entre g065 et g066 | Sélection du titre 9, notification acquittée, sauvegarde g067 locale | 2500 | 12008442 | 1 à 0x0 |

Les deux générations locales sont des bifurcations sur copies.
Les 6920 octets après le temps de jeu concordent avec le rejeu DS EUR.
Les quatre rechargements croisés de 1200 images retrouvent la sélection.
Sur les sept parcours en incluant la lecture courte, journaux normalisés
et supports sont identiques entre Linux et Win64.

Aucune des générations 2 à 128, ni des 366 images host.bin historiques
décodées dans les quatre premiers niveaux du dossier build de travail,
ne contient une seconde tenue ou un second disque. Ces corpus se recoupent.
Le champ à 0xa68 garde 0x00010001. La victoire naturelle archivée
contre le duelliste 69 ne peut attribuer ces objets. StoryEvent_CheckDuelist
demande une victoire contre un donateur avec un objet manquant et un
tirage inférieur à Duelist_GetClosetItemChance. Aucun objet n’a été
injecté dans un support. L’obtention en duel puis la sélection persistante
d’une nouvelle tenue et d’un nouveau disque restent à démontrer.

Le test isolé solo-items appelle les fonctions de production pour 16
duellistes et 19 attributions par cible. Il vérifie la liste, le masque
des objets manquants et le contenu du bloc Save en mémoire après chaque
attribution, y compris les objets 7 et 8 listés en ordre inverse pour
5 et 75. Il ne teste pas le tirage ni la scène qui remet le cadeau.

La revue antérieure review-supercharge couvre 4096 combinaisons de
priorité des résultats, dont Exodia et Dernier Tour. Les témoins ajoutés
dans solo-endings utilisent les deux camps et les tables de cartes EUR.

* Compte à rebours final conserve le tour de départ à la seconde résolution.
  À 19, le compteur seul est demandé. À 20, le traitement de la commande
  d’effet donne le résultat 7 à son propriétaire.
* Tableau de la destinée donne le résultat 4 avec les cinq cartes et 0
  dans les cinq positions où il en manque une.

Le premier essai local du banc sans tables de cartes a échoué.
Le banc initialise maintenant les tables comme review-supercharge.
Les deux programmes passent sur Linux et Win64. Ils ne valident pas
le déroulé intégral de ces victoires spéciales à la manette, le placement
automatique de chaque lettre ou tous les embranchements de Dernier Tour.
Aucun décompte exhaustif par carte n’est déduit de ces tests.

Depuis native avec les compilateurs habituels, dans un espace Wine hors réseau,

```sh
make -f tests/solo_items.mk build/direct/host/solo-items build/direct/win64/solo-items.exe build/direct/host/solo-endings build/direct/win64/solo-endings.exe
build/direct/host/solo-items
wine build/direct/win64/solo-items.exe
build/direct/host/solo-endings "$ROM"
wine build/direct/win64/solo-endings.exe "Z:$ROM"
```

## Inventaire des scènes

solo_inventory.py lit maintenant les 44 entrées C de gSceneTable
à l’adresse EUR 020c4204. L’ancienne table assembleur n’existe plus.
Les deux archives ont les mêmes 23 fournisseurs uniques, dont 11
unités d’amont et 12 adaptées. Les journaux g005 à g128 couvrent 11 modes.
Le contrôle supplementary valide les 12 paires suivantes, avec 11 supports
identiques et les 14 octets d’identité temporaire et de CRC connus à la création.

| Modes | Témoins réutilisés ou produits |
|---|---|
| 10, 16, 18, 20 | cards931/ac1008 et ac1011/{16,18,20}, éditeur, recettes, limites, catalogue |
| 24 | shop804/reg844, achat |
| 26, 28 | read et victory de cette passe |
| 30, 50 | mail2340 et records, courrier et liste des duellistes |
| 32, 42 | g002 et g001, mot de passe et création |
| 36 | credits1112/p1455, fin de partie |

Les traces archivées établissent les entrées de scène aux révisions
testées. Elles ne constituent pas une nouvelle campagne sur la branche
audio. Les 14 visites du quiz et la sauvegarde de fin figurent dans
la chaîne de campagne. Les masques de recettes évoluent entre g002 et
g128. La preuve historique d’écriture et d’effacement des recettes
personnelles utilise un support de test distinct.

Le lot ajoute des tests et corrige une fonction d’inventaire. Aucune
fonction de production, règle de duel, ressource audio ou entrée de
l’audit de fidélité n’est modifiée.
